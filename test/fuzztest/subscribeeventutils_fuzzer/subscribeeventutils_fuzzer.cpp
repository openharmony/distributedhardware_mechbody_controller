/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <fuzzer/FuzzedDataProvider.h>
#include "subscribe_event_utils.h"
#include "mc_camera_tracking_controller.h"

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

void FuzzAllFunctions(FuzzedDataProvider &provider)
{
    SubscribeEventUtils::GetInstance().Init();

    bool isCameraPermDisabled = provider.ConsumeBool();
    bool isCameraMuted = provider.ConsumeBool();
    bool isCameraDisabled = provider.ConsumeBool();
    SubscribeEventUtils::GetInstance().HandleCameraPermChange(isCameraPermDisabled);
    SubscribeEventUtils::GetInstance().HandleCameraMutedChange(isCameraMuted);
    McCameraTrackingController::GetInstance().HandleCameraDisabledChangeCallback(isCameraDisabled);

    SubscribeEventUtils::GetInstance().UnInit();
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzAllFunctions(provider);
    return 0;
}
