
/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "subscribe_event_utils.h"

#include "camera_manager.h"
#include "mechbody_controller_log.h"
#include "mc_camera_tracking_controller.h"
#include "notification_utils.h"
#include "hisysevent_utils.h"

namespace OHOS {
namespace MechBodyController {
namespace {
    const std::string TAG = "SubscribeEventUtils";
}

SubscribeEventUtils &SubscribeEventUtils::GetInstance()
{
    static auto instance = new SubscribeEventUtils();
    return *instance;
}

void SubscribeEventUtils::Init()
{
    HILOGI("enter");
    InitCameraDisabled();

    SubscribeCommonEvent();
    RegisterCameraDisablePolicyListener();
    RegisterCameraMuteListener();
}

void SubscribeEventUtils::UnInit()
{
    HILOGI("enter");
    UnSubscribeCommonEvent();
    UnRegisterCameraDisablePolicyListener();
    UnRegisterCameraMuteListener();
}

void SubscribeEventUtils::SubscribeCommonEvent()
{
    HILOGI("enter");
    if (commonEventMonitor_ != nullptr) {
        HILOGI("commonEvent already Subscribed");
        return;
    }
    EventFwk::MatchingSkills matchingSkills;
    matchingSkills.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
    EventFwk::CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    commonEventMonitor_ = std::make_shared<ExtCommonEventSubscriber>(subscribeInfo);
    bool ret = OHOS::EventFwk::CommonEventManager::SubscribeCommonEvent(commonEventMonitor_);
    HILOGI("commonEventMonitor subRet: %{public}d", ret);
}

void SubscribeEventUtils::UnSubscribeCommonEvent()
{
    HILOGI("enter");
    if (commonEventMonitor_ == nullptr) {
        HILOGI("commonEvent not subscribed");
        return;
    }
    auto monitor = std::move(commonEventMonitor_);
    bool ret = OHOS::EventFwk::CommonEventManager::UnSubscribeCommonEvent(monitor);
    HILOGI("UnSubscribeCommonEvent ret: %{public}d", ret);
}

void ExtCommonEventSubscriber::OnReceiveEvent(const EventFwk::CommonEventData &data)
{
    HILOGI("enter.");
    std::string action = data.GetWant().GetAction();
    if (action == EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED) {
        auto userId = data.GetCode();
        HILOGI("COMMON_EVENT_USER_SWITCHED. curUserId_: %{public}s, userId: %{public}s",
            GetAnonymUint32(static_cast<uint32_t>(curUserId_.load(std::memory_order_relaxed))).c_str(),
            GetAnonymUint32(static_cast<uint32_t>(userId)).c_str());
        if (curUserId_.load(std::memory_order_relaxed) == -1 || curUserId_.load(std::memory_order_relaxed) != userId) {
            McCameraTrackingController::GetInstance().UserIdChangeCallback();
        }
        curUserId_.store(userId, std::memory_order_relaxed);
    }
}

void CameraDisablePolicyCallback::PermDisablePolicyCallback(
    const Security::AccessToken::PermDisablePolicyInfo& info)
{
    HILOGI("enter. permissionName=%{public}s, isDisable=%{public}d",
        info.permissionName.c_str(), info.isDisable);
    if (info.permissionName != CAMERA_PERMISSION_NAME) {
        HILOGW("not camera permission, ignore");
        return;
    }
    SubscribeEventUtils::GetInstance().HandleCameraPermChange(info.isDisable);
}

void SubscribeEventUtils::RegisterCameraDisablePolicyListener()
{
    HILOGI("enter");
    if (cameraDisablePolicyCallback_ != nullptr) {
        HILOGI("camera disable policy listener already registered");
        return;
    }
    cameraDisablePolicyCallback_ = std::make_shared<CameraDisablePolicyCallback>();
    int32_t ret = Security::AccessToken::PrivacyKit::RegisterPermDisablePolicyCallback(
        cameraDisablePolicyCallback_);
    if (ret != 0) {
        HILOGE("RegisterPermDisablePolicyCallback failed, ret=%{public}d", ret);
        cameraDisablePolicyCallback_ = nullptr;
        return;
    }
    HILOGI("RegisterPermDisablePolicyCallback success");
}

void SubscribeEventUtils::UnRegisterCameraDisablePolicyListener()
{
    HILOGI("enter");
    if (cameraDisablePolicyCallback_ == nullptr) {
        HILOGI("camera disable policy listener not registered");
        return;
    }
    int32_t ret = Security::AccessToken::PrivacyKit::UnRegisterPermDisablePolicyCallback(
        cameraDisablePolicyCallback_);
    if (ret != 0) {
        HILOGE("UnRegisterPermDisablePolicyCallback failed, ret=%{public}d", ret);
    }
    cameraDisablePolicyCallback_ = nullptr;
    HILOGI("UnRegisterCameraDisablePolicyListener done");
}

void MechCameraMuteListener::OnCameraMute(bool muteMode) const
{
    HILOGI("OnCameraMute muteMode=%{public}d", muteMode);
    SubscribeEventUtils::GetInstance().HandleCameraMutedChange(muteMode);
}

void SubscribeEventUtils::RegisterCameraMuteListener()
{
    HILOGI("enter");
    if (cameraMuteListener_ != nullptr) {
        HILOGI("camera mute listener already registered");
        return;
    }
    cameraMuteListener_ = std::make_shared<MechCameraMuteListener>();
    CameraStandard::CameraManager::GetInstance()->RegisterCameraMuteListener(cameraMuteListener_);
    HILOGI("RegisterCameraMuteListener success");
}

void SubscribeEventUtils::UnRegisterCameraMuteListener()
{
    HILOGI("enter");
    if (cameraMuteListener_ == nullptr) {
        HILOGI("camera mute listener not registered");
        return;
    }
    CameraStandard::CameraManager::GetInstance()->UnregisterCameraMuteListener(cameraMuteListener_);
    cameraMuteListener_ = nullptr;
    HILOGI("UnRegisterCameraMuteListener done");
}

void SubscribeEventUtils::HandleCameraPermChange(bool isCameraPermDisabled)
{
    HILOGI("enter. isCameraPermDisabled_=%{public}d, isCameraMuted_=%{public}d, cur isCameraPermDisabled=%{public}d",
        isCameraPermDisabled_.load(), isCameraMuted_.load(), isCameraPermDisabled);
    if (isCameraPermDisabled_.load() != isCameraPermDisabled) {
        isCameraPermDisabled_.store(isCameraPermDisabled);

        bool isCameraDisabled = isCameraPermDisabled_.load() || isCameraMuted_.load();
        if (isCameraDisabled) {
            DoReportCameraDisabled();
            McCameraTrackingController::GetInstance().HandleCameraDisabledChangeCallback(isCameraDisabled);
        }
    }
}

void SubscribeEventUtils::HandleCameraMutedChange(bool isCameraMuted)
{
    HILOGI("enter. isCameraPermDisabled_=%{public}d, isCameraMuted_=%{public}d, cur isCameraMuted=%{public}d",
        isCameraPermDisabled_.load(), isCameraMuted_.load(), isCameraMuted);
    if (isCameraMuted_.load() != isCameraMuted) {
        isCameraMuted_.store(isCameraMuted);

        bool isCameraDisabled = isCameraPermDisabled_.load() || isCameraMuted_.load();
        if (isCameraDisabled) {
            DoReportCameraDisabled();
            McCameraTrackingController::GetInstance().HandleCameraDisabledChangeCallback(isCameraDisabled);
        }
    }
}

void SubscribeEventUtils::InitCameraDisabled()
{
    bool isCameraPermDisabled = false;
    int32_t ret = Security::AccessToken::PrivacyKit::GetDisablePolicy(CAMERA_PERMISSION_NAME, isCameraPermDisabled);
    if (ret != 0) {
        HILOGW("GetDisablePolicy failed, ret=%{public}d", ret);
    }
    isCameraPermDisabled_.store(isCameraPermDisabled);
    bool isCameraMuted = CameraStandard::CameraManager::GetInstance()->IsCameraMuted();
    isCameraMuted_.store(isCameraMuted);
    
    HILOGI("isCameraPermDisabled_=%{public}d, isCameraMuted_=%{public}d",
        isCameraPermDisabled_.load(), isCameraMuted_.load());
    bool isCameraDisabled = isCameraPermDisabled_.load() || isCameraMuted_.load();
    DoReportCameraDisabled();
    McCameraTrackingController::GetInstance().HandleCameraDisabledChangeCallback(isCameraDisabled);
}

void SubscribeEventUtils::DoReportCameraDisabled()
{
    HILOGI("enter, isCameraPermDisabled_=%{public}d, isCameraMuted_=%{public}d",
        isCameraPermDisabled_.load(), isCameraMuted_.load());
    MechkitControlInfo controlInfo = {0};
    controlInfo.cameraStatus = static_cast<uint8_t>((isCameraPermDisabled_.load() ? 0 : CAMERA_STATUS_MDM_ENABLED_BIT) |
        (isCameraMuted_.load() ? 0 : CAMERA_STATUS_MUTE_ENABLED_BIT));
    HILOGI("controlInfo.cameraStatus=%{public}u", controlInfo.cameraStatus);
    HisyseventUtils::DoReportMechkitControlStatisticEvent(controlInfo);
}
}
}
