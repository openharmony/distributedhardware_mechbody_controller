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

#include "set_mech_camera_tracking_layout_cmd_fuzzer.h"
#include <securec.h>
#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include "mc_set_mech_camera_tracking_layout_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"

namespace OHOS {
namespace MechBodyController {

static LayoutParams ConstructLayoutParams(FuzzedDataProvider& provider)
{
    LayoutParams params;

    params.isDefault = provider.ConsumeBool();
    params.offsetX = provider.ConsumeFloatingPoint<float>();
    params.offsetY = provider.ConsumeFloatingPoint<float>();

    return params;
}

void TestConstructorAndMarshal(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    LayoutParams params = ConstructLayoutParams(provider);

    SetMechCameraTrackingLayoutCmd cmd(params);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        (void)buffer->Size();
        (void)buffer->Data();
    }

    const LayoutParams& retrievedParams = cmd.GetParams();
    (void)retrievedParams.isDefault;
    (void)retrievedParams.offsetX;
    (void)retrievedParams.offsetY;
}

void TestTriggerResponse(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    LayoutParams params = ConstructLayoutParams(provider);

    SetMechCameraTrackingLayoutCmd cmd(params);

    bool callbackCalled = false;
    cmd.SetResponseCallback([&callbackCalled]() {
        callbackCalled = true;
    });

    cmd.TriggerResponse(nullptr);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        cmd.TriggerResponse(buffer);
    }

    uint8_t result = cmd.GetResult();
    (void)result;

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