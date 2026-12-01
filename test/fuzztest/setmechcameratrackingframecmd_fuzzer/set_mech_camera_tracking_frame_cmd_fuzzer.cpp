/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "set_mech_camera_tracking_frame_cmd_fuzzer.h"
#include <securec.h>
#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include "mc_set_mech_camera_tracking_frame_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"
#include "mechbody_controller_enums.h"

namespace OHOS {
namespace MechBodyController {

static TrackingFrameParams ConstructTrackingFrameParams(FuzzedDataProvider& provider)
{
    TrackingFrameParams params;

    params.targetId = provider.ConsumeIntegral<uint16_t>();
    params.timeStamp = provider.ConsumeIntegral<uint64_t>();
    params.objectType = provider.ConsumeIntegral<uint8_t>();
    params.fovV = provider.ConsumeFloatingPoint<float>();
    params.fovH = provider.ConsumeFloatingPoint<float>();
    params.isRecording = provider.ConsumeBool();
    params.timeDelay = provider.ConsumeIntegral<uint32_t>();

    params.confidence = static_cast<ConfidenceLevel>(provider.ConsumeIntegral<uint8_t>());
    params.cameraType = static_cast<CameraType>(provider.ConsumeIntegral<uint8_t>());

    params.roi.x = provider.ConsumeFloatingPoint<float>();
    params.roi.y = provider.ConsumeFloatingPoint<float>();
    params.roi.width = provider.ConsumeFloatingPoint<float>();
    params.roi.height = provider.ConsumeFloatingPoint<float>();

    return params;
}

void TestConstructorAndMarshal(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    TrackingFrameParams params = ConstructTrackingFrameParams(provider);

    SetMechCameraTrackingFrameCmd cmd(params);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        (void)buffer->Size();
        (void)buffer->Data();
    }

    const TrackingFrameParams& retrievedParams = cmd.GetParams();
    (void)retrievedParams.timeStamp;
    (void)retrievedParams.targetId;
}

void TestTriggerResponse(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    TrackingFrameParams params = ConstructTrackingFrameParams(provider);

    SetMechCameraTrackingFrameCmd cmd(params);

    bool callbackCalled = false;
    cmd.SetResponseCallback([&callbackCalled]() {
        callbackCalled = true;
    });

    cmd.TriggerResponse(nullptr);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        cmd.TriggerResponse(buffer);
    }

    (void)callbackCalled;
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (data == nullptr || size == 0) {
        return 0;
    }

    OHOS::MechBodyController::TestConstructorAndMarshal(data, size);
    OHOS::MechBodyController::TestTriggerResponse(data, size);

    return 0;
}