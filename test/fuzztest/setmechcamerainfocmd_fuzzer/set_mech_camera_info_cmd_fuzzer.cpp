/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "set_mech_camera_info_cmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include <securec.h>

#include "mc_set_mech_camera_info_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"
#include "mechbody_controller_enums.h"

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_1 = 1;
static constexpr uint32_t FUZZ_VAL_3 = 3;

namespace OHOS {
namespace MechBodyController {

static void FuzzSetMechCameraInfoCmd(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    CameraInfoParams params;
    params.fovH = provider.ConsumeIntegral<uint8_t>();
    params.fovV = provider.ConsumeIntegral<uint8_t>();
    params.zoomFactor = provider.ConsumeFloatingPoint<float>();
    params.isRecording = provider.ConsumeBool();

    uint8_t cameraTypeValue = provider.ConsumeIntegralInRange<uint8_t>(FUZZ_VAL_1, FUZZ_VAL_3);
    params.cameraType = static_cast<CameraType>(cameraTypeValue);

    SetMechCameraInfoCmd cmd(params);

    auto marshalBuffer = cmd.Marshal();
    if (marshalBuffer != nullptr) {
        (void)marshalBuffer->Size();
    }

    const CameraInfoParams &retrievedParams = cmd.GetParams();
    (void)retrievedParams.fovH;
    (void)retrievedParams.fovV;
    (void)retrievedParams.zoomFactor;
    (void)retrievedParams.isRecording;
    (void)retrievedParams.cameraType;

    bool shouldSetNull = provider.ConsumeBool();
    std::shared_ptr<MechDataBuffer> responseBuffer = nullptr;

    if (!shouldSetNull) {
        responseBuffer = std::make_shared<MechDataBuffer>(1);
    }
    cmd.TriggerResponse(responseBuffer);

    cmd.SetResponseCallback([]() {
    });

    cmd.TriggerResponse(responseBuffer);

    cmd.SetTimeoutCallback([]() {
    });
    cmd.TriggerTimeout();

    cmd.SetTimeoutResetCallback([]() {
    });
    cmd.TriggerTimeoutReset();

    (void)cmd.GetCmdSet();
    (void)cmd.GetCmdId();
    (void)cmd.GetReqSize();
    (void)cmd.GetRspSize();
    (void)cmd.GetTimeoutMs();
    (void)cmd.GetRetryTimes();
    (void)cmd.NeedResponse();
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::FuzzSetMechCameraInfoCmd(data, size);
    return 0;
}