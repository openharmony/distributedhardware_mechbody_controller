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
#include "notification_utils.h"

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage, readability-identifier-naming, G.NAM.03)
#define private public
#include "load_mechbody_adapter.h"
#undef private

using namespace OHOS::MechBodyController;
// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_3 = 3;

namespace {

// Mock function to simulate background support
static bool MockIsSupportBackground()
{
    return true;
}

void SetupMockBackgroundSupport()
{
    // Set the mock function pointer to return true
    MechbodyAdapterUtils::isSupportBackgroundFunc_ = MockIsSupportBackground;
}

void FuzzCancelNotification(FuzzedDataProvider &provider)
{
    int32_t notificationId = provider.ConsumeIntegral<int32_t>();
    NotificationUtils::CancelNotification(static_cast<NotificationType>(notificationId));
}

void FuzzSendAndCancel(FuzzedDataProvider &provider)
{
    SetupMockBackgroundSupport();
    NotificationUtils::SendNotification(NotificationType::NOTIFICATION_TYPE_CONNECTED_CAPSULE);
    int32_t notificationId = provider.ConsumeIntegral<int32_t>();
    NotificationUtils::CancelNotification(static_cast<NotificationType>(notificationId));
}

void FuzzCancelMultiple(FuzzedDataProvider &provider)
{
    int32_t iterations = provider.ConsumeIntegralInRange<int32_t>(1, FUZZ_VAL_3);

    for (int32_t i = 0; i < iterations; i++) {
        int32_t notificationId = provider.ConsumeIntegral<int32_t>();
        NotificationUtils::CancelNotification(static_cast<NotificationType>(notificationId));
    }
}

void FuzzSendInvalidType(FuzzedDataProvider &provider)
{
    NotificationType invalidType = static_cast<NotificationType>(provider.ConsumeIntegral<int32_t>());
    NotificationUtils::SendNotification(invalidType);
}

void FuzzCancelBoundaryValues(FuzzedDataProvider &provider)
{
    int32_t boundaryValues[] = {INT32_MIN, -1, 0, 1, INT32_MAX};

    for (auto notificationId : boundaryValues) {
        if (provider.ConsumeBool()) {
            NotificationUtils::CancelNotification(static_cast<NotificationType>(notificationId));
        }
    }
}

void FuzzSendCapsuleMultiple(FuzzedDataProvider &provider)
{
    SetupMockBackgroundSupport();
    int32_t iterations = provider.ConsumeIntegralInRange<int32_t>(1, FUZZ_VAL_3);

    for (int32_t i = 0; i < iterations; i++) {
        NotificationUtils::SendNotification(NotificationType::NOTIFICATION_TYPE_CONNECTED_CAPSULE);
    }
}

void FuzzSubscriberCallbacks(FuzzedDataProvider &provider)
{
    (void)provider;
    LocalLiveViewSubscriber subscriber;

    subscriber.OnConnected();
    subscriber.OnDisconnected();
    subscriber.OnDied();

    int32_t notificationId = provider.ConsumeIntegral<int32_t>();
    OHOS::sptr<OHOS::Notification::NotificationButtonOption> buttonOption =
        new OHOS::Notification::NotificationButtonOption();
    subscriber.OnResponse(notificationId, buttonOption);
}

void FuzzNotificationSequence(FuzzedDataProvider &provider)
{
    int32_t notificationId = provider.ConsumeIntegral<int32_t>();
    NotificationUtils::CancelNotification(static_cast<NotificationType>(notificationId));

    SetupMockBackgroundSupport();
    NotificationUtils::SendNotification(NotificationType::NOTIFICATION_TYPE_CONNECTED_CAPSULE);

    notificationId = provider.ConsumeIntegral<int32_t>();
    NotificationUtils::CancelNotification(static_cast<NotificationType>(notificationId));
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzNotificationSequence(provider);
    FuzzSubscriberCallbacks(provider);
    FuzzSendCapsuleMultiple(provider);
    FuzzCancelBoundaryValues(provider);
    FuzzSendInvalidType(provider);
    FuzzCancelMultiple(provider);
    FuzzSendAndCancel(provider);
    FuzzCancelNotification(provider);
    return 0;
}