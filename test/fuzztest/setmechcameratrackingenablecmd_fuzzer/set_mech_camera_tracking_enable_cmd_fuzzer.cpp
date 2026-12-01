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

#include "set_mech_camera_tracking_enable_cmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include <securec.h>

#include "mc_set_mech_camera_tracking_enable_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_enums.h"

namespace OHOS {
namespace MechBodyController {

constexpr size_t BUFFER_SIZE = 3;
static void FuzzSetMechCameraTrackingEnableCmd(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    uint8_t statusValue = provider.ConsumeIntegral<uint8_t>();
    MechTrackingStatus status = static_cast<MechTrackingStatus>(statusValue);

    SetMechCameraTrackingEnableCmd cmd(status);

    auto marshalBuffer = cmd.Marshal();
    if (marshalBuffer != nullptr) {
        (void)marshalBuffer->Size();
    }

    MechTrackingStatus retrievedStatus = cmd.GetStatus();
    (void)retrievedStatus;

    (void)cmd.GetResult();

    bool shouldSetNull = provider.ConsumeBool();
    std::shared_ptr<MechDataBuffer> responseBuffer = nullptr;

    if (!shouldSetNull && size > 0) {
        responseBuffer = std::make_shared<MechDataBuffer>(BUFFER_SIZE);
        if (responseBuffer != nullptr) {
            responseBuffer->AppendUint8(0x02);
            responseBuffer->AppendUint8(0x28);

            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            responseBuffer->AppendUint8(result);
        }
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
    OHOS::MechBodyController::FuzzSetMechCameraTrackingEnableCmd(data, size);
    return 0;
}