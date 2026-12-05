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
#include "mccontrolleripcdeathlistener_fuzzer.h"
#include "mc_controller_ipc_death_listener.h"
#include "mechbody_controller_service.h"
#include "mc_camera_tracking_controller.h"

using namespace OHOS;
using namespace OHOS::MechBodyController;

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_7 = 7;

namespace {

enum class TestFunctionId {
    FUZZ_ON_REMOTE_DIED_WITH_DEVICE_ATTACH_CALLBACK = 0,
    FUZZ_ON_REMOTE_DIED_WITH_TRACKING_EVENT_CALLBACK = 1,
    FUZZ_ON_REMOTE_DIED_WITH_ROTATION_AXES_STATUS_CALLBACK = 2,
    FUZZ_ON_REMOTE_DIED_WITH_COMMAND_CHANNEL = 3,
    FUZZ_ON_REMOTE_DIED_WITH_BOUNDARY_TOKEN_ID = 4,
    FUZZ_ON_REMOTE_DIED_WITH_ALL_OBJECT_TYPES = 5,
    FUZZ_ON_REMOTE_DIED_WITH_RANDOM_VALUES = 6,
    FUZZ_MULTIPLE_ON_REMOTE_DIED_CALLS = 7
};

void FuzzOnRemoteDiedWithDeviceAttachCallback(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    listener.tokenId_ = provider.ConsumeIntegral<uint64_t>();
    listener.objectType_ = RemoteObjectType::DEVICE_ATTACH_CALLBACK;
    wptr<IRemoteObject> object;
    listener.OnRemoteDied(object);
}

void FuzzOnRemoteDiedWithTrackingEventCallback(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    listener.tokenId_ = provider.ConsumeIntegral<uint64_t>();
    listener.objectType_ = RemoteObjectType::TRACKING_EVENT_CALLBACK;
    wptr<IRemoteObject> object;
    listener.OnRemoteDied(object);
}

void FuzzOnRemoteDiedWithRotationAxesStatusCallback(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    listener.tokenId_ = provider.ConsumeIntegral<uint64_t>();
    listener.objectType_ = RemoteObjectType::ROTATION_AXES_STATUS_CALLBACK;
    wptr<IRemoteObject> object;
    listener.OnRemoteDied(object);
}

void FuzzOnRemoteDiedWithCommandChannel(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    listener.tokenId_ = provider.ConsumeIntegral<uint64_t>();
    listener.objectType_ = RemoteObjectType::COMMAND_CHANNEL;
    wptr<IRemoteObject> object;
    listener.OnRemoteDied(object);
}

void FuzzOnRemoteDiedWithBoundaryTokenId(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    int minValue = 0;
    int maxValue = 3;
    listener.tokenId_ = provider.ConsumeBool() ? 0 : UINT64_MAX;
    listener.objectType_ = static_cast<RemoteObjectType>(
        provider.ConsumeIntegralInRange<int32_t>(minValue, maxValue));
    wptr<IRemoteObject> object;
    listener.OnRemoteDied(object);
}

void FuzzOnRemoteDiedWithAllObjectTypes(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    listener.tokenId_ = provider.ConsumeIntegral<uint64_t>();
    int minValue = 0;
    int maxValue = 4;
    int32_t objectType = provider.ConsumeIntegralInRange<int32_t>(minValue, maxValue);
    listener.objectType_ = static_cast<RemoteObjectType>(objectType);
    wptr<IRemoteObject> object;
    listener.OnRemoteDied(object);
}

void FuzzOnRemoteDiedWithRandomValues(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    listener.tokenId_ = provider.ConsumeIntegral<uint64_t>();
    listener.objectType_ = static_cast<RemoteObjectType>(
        provider.ConsumeIntegral<int32_t>());
    wptr<IRemoteObject> object;
    listener.OnRemoteDied(object);
}

void FuzzMultipleOnRemoteDiedCalls(FuzzedDataProvider &provider)
{
    MechControllerIpcDeathListener listener;
    int startValue = 0;
    int endValue = 3;
    listener.tokenId_ = provider.ConsumeIntegral<uint64_t>();
    listener.objectType_ = static_cast<RemoteObjectType>(
        provider.ConsumeIntegralInRange<int32_t>(startValue, endValue));
    wptr<IRemoteObject> object;

    int minValue = 1;
    int maxValue = 5;
    // Call OnRemoteDied multiple times
    int32_t callCount = provider.ConsumeIntegralInRange<int32_t>(minValue, maxValue);
    for (int32_t i = 0; i < callCount; ++i) {
        listener.OnRemoteDied(object);
    }
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    int32_t testFunctionId = provider.ConsumeIntegralInRange<int32_t>(FUZZ_VAL_0, FUZZ_VAL_7);

    switch (static_cast<TestFunctionId>(testFunctionId)) {
        case TestFunctionId::FUZZ_ON_REMOTE_DIED_WITH_DEVICE_ATTACH_CALLBACK:
            FuzzOnRemoteDiedWithDeviceAttachCallback(provider);
            break;
        case TestFunctionId::FUZZ_ON_REMOTE_DIED_WITH_TRACKING_EVENT_CALLBACK:
            FuzzOnRemoteDiedWithTrackingEventCallback(provider);
            break;
        case TestFunctionId::FUZZ_ON_REMOTE_DIED_WITH_ROTATION_AXES_STATUS_CALLBACK:
            FuzzOnRemoteDiedWithRotationAxesStatusCallback(provider);
            break;
        case TestFunctionId::FUZZ_ON_REMOTE_DIED_WITH_COMMAND_CHANNEL:
            FuzzOnRemoteDiedWithCommandChannel(provider);
            break;
        case TestFunctionId::FUZZ_ON_REMOTE_DIED_WITH_BOUNDARY_TOKEN_ID:
            FuzzOnRemoteDiedWithBoundaryTokenId(provider);
            break;
        case TestFunctionId::FUZZ_ON_REMOTE_DIED_WITH_ALL_OBJECT_TYPES:
            FuzzOnRemoteDiedWithAllObjectTypes(provider);
            break;
        case TestFunctionId::FUZZ_ON_REMOTE_DIED_WITH_RANDOM_VALUES:
            FuzzOnRemoteDiedWithRandomValues(provider);
            break;
        case TestFunctionId::FUZZ_MULTIPLE_ON_REMOTE_DIED_CALLS:
            FuzzMultipleOnRemoteDiedCalls(provider);
            break;
        default:
            break;
    }

    return 0;
}