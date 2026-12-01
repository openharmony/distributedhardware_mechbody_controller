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

#ifndef OHOS_SUBSCRIBE_EVENT_UTILS_H
#define OHOS_SUBSCRIBE_EVENT_UTILS_H

#include "common_event_data.h"
#include "common_event_manager.h"
#include "common_event_subscriber.h"
#include "common_event_support.h"
#include "common_event.h"
#include "disable_policy_change_callback.h"
#include "privacy_kit.h"
#include "camera_manager.h"


const std::string CAMERA_PERMISSION_NAME = "ohos.permission.CAMERA";

constexpr uint8_t CAMERA_STATUS_MDM_ENABLED_BIT = 0x02;
constexpr uint8_t CAMERA_STATUS_MUTE_ENABLED_BIT = 0x01;

namespace OHOS {
namespace MechBodyController {

class CameraDisablePolicyCallback : public Security::AccessToken::DisablePolicyChangeCallback {
public:
    CameraDisablePolicyCallback() : DisablePolicyChangeCallback({CAMERA_PERMISSION_NAME}) {}
    ~CameraDisablePolicyCallback() override = default;
    void PermDisablePolicyCallback(const Security::AccessToken::PermDisablePolicyInfo& info) override;
};

class MechCameraMuteListener : public CameraStandard::CameraMuteListener {
public:
    MechCameraMuteListener() = default;
    ~MechCameraMuteListener() override = default;
    void OnCameraMute(bool muteMode) const override;
};

class ExtCommonEventSubscriber : public EventFwk::CommonEventSubscriber {
public:
    explicit ExtCommonEventSubscriber(const EventFwk::CommonEventSubscribeInfo &info) : CommonEventSubscriber(info)
    {}
    ~ExtCommonEventSubscriber()
    {}
    void OnReceiveEvent(const EventFwk::CommonEventData &data) override;

private:
    std::atomic<int32_t> curUserId_{-1};
};

class SubscribeEventUtils {
public:
    static SubscribeEventUtils &GetInstance();
    void Init();
    void UnInit();

    void HandleCameraPermChange(bool isCameraPermDisabled);
    void HandleCameraMutedChange(bool isCameraMuted);

private:
    SubscribeEventUtils() = default;
    ~SubscribeEventUtils() = default;
    void SubscribeCommonEvent();
    void UnSubscribeCommonEvent();
    void RegisterCameraDisablePolicyListener();
    void UnRegisterCameraDisablePolicyListener();
    void RegisterCameraMuteListener();
    void UnRegisterCameraMuteListener();

    void InitCameraDisabled();
    void DoReportCameraDisabled();

private:
    std::shared_ptr<ExtCommonEventSubscriber> commonEventMonitor_ = nullptr;
    std::shared_ptr<CameraDisablePolicyCallback> cameraDisablePolicyCallback_ = nullptr;
    std::shared_ptr<MechCameraMuteListener> cameraMuteListener_ = nullptr;
    
    std::atomic<bool> isCameraPermDisabled_{false};
    std::atomic<bool> isCameraMuted_{false};
};
} // namespace MechBodyController
} // namespace OHOS
#endif