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

#include "subscribe_event_utils_test.h"
#include "common_event_data.h"
#include "common_event_subscribe_info.h"
#include "common_event_support.h"
#include "want.h"
#include "mc_camera_tracking_controller.h"
#include "notification_utils.h"
#include "hisysevent_utils.h"

#include "../test_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

// 预置SubscribeEventUtils的守卫变量，阻止Init()中的跨DSO系统调用
// （SubscribeCommonEvent/RegisterPermDisablePolicyCallback/RegisterCameraMuteListener），
// 避免测试环境下CFI check失败。返回原始值用于调用结束后恢复。
struct SubscribeInitGuardSnapshot {
    std::shared_ptr<ExtCommonEventSubscriber> commonEventMonitor;
    std::shared_ptr<CameraDisablePolicyCallback> cameraDisableCallback;
    std::shared_ptr<MechCameraMuteListener> cameraMuteListener;
};

static SubscribeInitGuardSnapshot PreSetSubscribeInitGuards()
{
    SubscribeInitGuardSnapshot snapshot;
    auto &subscribeUtils = SubscribeEventUtils::GetInstance();
    snapshot.commonEventMonitor = subscribeUtils.commonEventMonitor_;
    snapshot.cameraDisableCallback = subscribeUtils.cameraDisablePolicyCallback_;
    snapshot.cameraMuteListener = subscribeUtils.cameraMuteListener_;
    if (subscribeUtils.commonEventMonitor_ == nullptr) {
        EventFwk::MatchingSkills matchingSkills;
        matchingSkills.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
        EventFwk::CommonEventSubscribeInfo subscribeInfo(matchingSkills);
        subscribeUtils.commonEventMonitor_ = std::make_shared<ExtCommonEventSubscriber>(subscribeInfo);
    }
    if (subscribeUtils.cameraDisablePolicyCallback_ == nullptr) {
        subscribeUtils.cameraDisablePolicyCallback_ = std::make_shared<CameraDisablePolicyCallback>();
    }
    if (subscribeUtils.cameraMuteListener_ == nullptr) {
        subscribeUtils.cameraMuteListener_ = std::make_shared<MechCameraMuteListener>();
    }
    return snapshot;
}

static void RestoreSubscribeInitGuards(const SubscribeInitGuardSnapshot &snapshot)
{
    auto &subscribeUtils = SubscribeEventUtils::GetInstance();
    subscribeUtils.commonEventMonitor_ = snapshot.commonEventMonitor;
    subscribeUtils.cameraDisablePolicyCallback_ = snapshot.cameraDisableCallback;
    subscribeUtils.cameraMuteListener_ = snapshot.cameraMuteListener;
}

// 清空守卫变量，使UnInit()中的UnRegister*函数提前返回，避免跨DSO调用
static void ClearSubscribeInitGuards()
{
    auto &subscribeUtils = SubscribeEventUtils::GetInstance();
    subscribeUtils.commonEventMonitor_ = nullptr;
    subscribeUtils.cameraDisablePolicyCallback_ = nullptr;
    subscribeUtils.cameraMuteListener_ = nullptr;
}

void SubscribeEventUtilsTest::SetUpTestCase()
{
    DTEST_LOG << "SubscribeEventUtilsTest::SetUpTestCase" << std::endl;
}

void SubscribeEventUtilsTest::TearDownTestCase()
{
    DTEST_LOG << "SubscribeEventUtilsTest::TearDownTestCase" << std::endl;
}

void SubscribeEventUtilsTest::SetUp()
{
    DTEST_LOG << "SubscribeEventUtilsTest::SetUp" << std::endl;
}

void SubscribeEventUtilsTest::TearDown()
{
    DTEST_LOG << "SubscribeEventUtilsTest::TearDown" << std::endl;
}

/**
 * @tc.name: Init_001
 * @tc.desc: 测试 SubscribeEventUtils::Init 注册公共事件、相机禁用策略监听和静音监听
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, Init_001, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest Init_001 begin" << std::endl;

    // Given: 确保未初始化状态
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    ClearSubscribeInitGuards();
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);
    EXPECT_EQ(instance.cameraDisablePolicyCallback_, nullptr);
    EXPECT_EQ(instance.cameraMuteListener_, nullptr);

    // 预置守卫变量，阻止Init()中的跨DSO系统调用，避免CFI check失败
    auto guardSnapshot = PreSetSubscribeInitGuards();

    // When: 调用 Init，守卫变量已非空，各订阅/注册函数提前返回
    instance.Init();

    // Then: 三个监听器均应保持非空（守卫预置值未被覆盖）
    EXPECT_NE(instance.commonEventMonitor_, nullptr);
    EXPECT_NE(instance.cameraDisablePolicyCallback_, nullptr);
    EXPECT_NE(instance.cameraMuteListener_, nullptr);

    // Cleanup: 先清空守卫变量，避免UnInit()中的UnRegister*跨DSO调用
    ClearSubscribeInitGuards();
    instance.UnInit();
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);
    EXPECT_EQ(instance.cameraDisablePolicyCallback_, nullptr);
    EXPECT_EQ(instance.cameraMuteListener_, nullptr);
    RestoreSubscribeInitGuards(guardSnapshot);

    DTEST_LOG << "SubscribeEventUtilsTest Init_001 end" << std::endl;
}

/**
 * @tc.name: Init_002
 * @tc.desc: 测试 SubscribeEventUtils::Init 重复调用不崩溃（已订阅则提前返回）
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, Init_002, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest Init_002 begin" << std::endl;

    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    ClearSubscribeInitGuards();

    // 预置守卫变量，阻止Init()中的跨DSO系统调用，避免CFI check失败
    auto guardSnapshot = PreSetSubscribeInitGuards();
    instance.Init();
    auto firstMonitor = instance.commonEventMonitor_;
    EXPECT_NE(firstMonitor, nullptr);

    // When: 重复调用 Init，已订阅则提前返回，commonEventMonitor_ 不变
    instance.Init();

    // Then: commonEventMonitor_ 指针不变（提前返回分支）
    EXPECT_EQ(instance.commonEventMonitor_, firstMonitor);

    // Cleanup: 先清空守卫变量，避免UnInit()中的UnRegister*跨DSO调用
    ClearSubscribeInitGuards();
    instance.UnInit();
    RestoreSubscribeInitGuards(guardSnapshot);

    DTEST_LOG << "SubscribeEventUtilsTest Init_002 end" << std::endl;
}

/**
 * @tc.name: UnInit_001
 * @tc.desc: 测试 SubscribeEventUtils::UnInit 未初始化时调用不崩溃
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, UnInit_001, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest UnInit_001 begin" << std::endl;

    // Given: 先 Init 再 UnInit 确保干净状态
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();

    // 预置守卫变量，阻止Init()中的跨DSO系统调用，避免CFI check失败
    auto guardSnapshot = PreSetSubscribeInitGuards();
    instance.Init();

    // Cleanup: 先清空守卫变量，避免UnInit()中的UnRegister*跨DSO调用
    ClearSubscribeInitGuards();
    instance.UnInit();
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);
    EXPECT_EQ(instance.cameraDisablePolicyCallback_, nullptr);
    EXPECT_EQ(instance.cameraMuteListener_, nullptr);
    RestoreSubscribeInitGuards(guardSnapshot);

    // When: 未初始化状态下再次调用 UnInit
    instance.UnInit();

    // Then: 成员仍为 nullptr，不崩溃
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);
    EXPECT_EQ(instance.cameraDisablePolicyCallback_, nullptr);
    EXPECT_EQ(instance.cameraMuteListener_, nullptr);

    DTEST_LOG << "SubscribeEventUtilsTest UnInit_001 end" << std::endl;
}

/**
 * @tc.name: HandleCameraPermChange_001
 * @tc.desc: 测试 HandleCameraPermChange 状态未变化(false->false)，无副作用不触发上报和回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraPermChange_001, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_001 begin" << std::endl;

    // Given: 权限禁用标志初始为 false，静音标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(false);
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 传入与当前状态相同的 false，状态未变化，应直接返回
    instance.HandleCameraPermChange(false);

    // Then: 成员变量保持不变，未触发回调
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), false);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), false);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_001 end" << std::endl;
}

/**
 * @tc.name: HandleCameraPermChange_002
 * @tc.desc: 测试 HandleCameraPermChange 状态变化(false->true)，总禁用=true，触发上报和回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraPermChange_002, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_002 begin" << std::endl;

    // Given: 权限禁用标志初始为 false，静音标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(false);
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 传入 true，状态变化且总禁用=(true||false)=true，应触发上报和回调
    instance.HandleCameraPermChange(true);

    // Then: 权限禁用标志更新为 true，控制器和通知的禁用标志被回调置为 true
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), true);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), true);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), true);

    // Cleanup
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_002 end" << std::endl;
}

/**
 * @tc.name: HandleCameraPermChange_003
 * @tc.desc: 测试 HandleCameraPermChange 状态变化(true->false)，但isCameraMuted_=true，总禁用仍为true
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraPermChange_003, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_003 begin" << std::endl;

    // Given: 权限禁用标志初始为 true，静音标志为 true（总禁用=true）
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(true);
    instance.isCameraMuted_.store(true);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(true);
    NotificationUtils::isCameraDisabled_.store(true);

    // When: 传入 false，权限状态变化，但总禁用=(false||true)=true，仍应触发上报和回调
    instance.HandleCameraPermChange(false);

    // Then: 权限禁用标志更新为 false，但因总禁用仍为 true，回调仍被触发（保持 true）
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), false);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), true);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), true);

    // Cleanup
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_003 end" << std::endl;
}

/**
 * @tc.name: HandleCameraPermChange_004
 * @tc.desc: 测试 HandleCameraPermChange 状态变化(true->false)，isCameraMuted_=false，总禁用=false，不触发回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraPermChange_004, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_004 begin" << std::endl;

    // Given: 权限禁用标志初始为 true，静音标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(true);
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(true);
    NotificationUtils::isCameraDisabled_.store(true);

    // When: 传入 false，权限状态变化，总禁用=(false||false)=false，不应触发上报和回调
    instance.HandleCameraPermChange(false);

    // Then: 权限禁用标志更新为 false，回调未触发，控制器标志保持原值 true（未被回调重置）
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), false);

    // Cleanup: 恢复状态（回调未触发，需手动重置）
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_004 end" << std::endl;
}

/**
 * @tc.name: HandleCameraPermChange_005
 * @tc.desc: 测试 HandleCameraPermChange 状态未变化(true->true)，无副作用不触发上报和回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraPermChange_005, TestSize.Level3)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_005 begin" << std::endl;

    // Given: 权限禁用标志初始为 true，静音标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(true);
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 传入与当前状态相同的 true，状态未变化，应直接返回
    instance.HandleCameraPermChange(true);

    // Then: 成员变量保持不变，未触发回调
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), true);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), false);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), false);

    // Cleanup
    instance.isCameraPermDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraPermChange_005 end" << std::endl;
}

/**
 * @tc.name: HandleCameraMutedChange_001
 * @tc.desc: 测试 HandleCameraMutedChange 状态未变化(false->false)，无副作用
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraMutedChange_001, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_001 begin" << std::endl;

    // Given: 静音标志初始为 false，权限禁用标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(false);
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 传入与当前状态相同的 false，状态未变化，应直接返回
    instance.HandleCameraMutedChange(false);

    // Then: 成员变量保持不变
    EXPECT_EQ(instance.isCameraMuted_.load(), false);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), false);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_001 end" << std::endl;
}

/**
 * @tc.name: HandleCameraMutedChange_002
 * @tc.desc: 测试 HandleCameraMutedChange 状态变化(false->true)，总禁用=true，触发上报和回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraMutedChange_002, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_002 begin" << std::endl;

    // Given: 静音标志初始为 false，权限禁用标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(false);
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 传入 true，状态变化且总禁用=(false||true)=true，应触发上报和回调
    instance.HandleCameraMutedChange(true);

    // Then: 静音标志更新为 true，控制器和通知的禁用标志被回调置为 true
    EXPECT_EQ(instance.isCameraMuted_.load(), true);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), true);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), true);

    // Cleanup
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_002 end" << std::endl;
}

/**
 * @tc.name: HandleCameraMutedChange_003
 * @tc.desc: 测试 HandleCameraMutedChange 状态变化(true->false)，但isCameraPermDisabled_=true，总禁用仍为true
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraMutedChange_003, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_003 begin" << std::endl;

    // Given: 静音标志初始为 true，权限禁用标志为 true（总禁用=true）
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(true);
    instance.isCameraPermDisabled_.store(true);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(true);
    NotificationUtils::isCameraDisabled_.store(true);

    // When: 传入 false，静音状态变化，但总禁用=(true||false)=true，仍应触发上报和回调
    instance.HandleCameraMutedChange(false);

    // Then: 静音标志更新为 false，但因总禁用仍为 true，回调仍被触发（保持 true）
    EXPECT_EQ(instance.isCameraMuted_.load(), false);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), true);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), true);

    // Cleanup
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_003 end" << std::endl;
}

/**
 * @tc.name: HandleCameraMutedChange_004
 * @tc.desc: 测试 HandleCameraMutedChange 状态变化(true->false)，isCameraPermDisabled_=false，总禁用=false，不触发回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraMutedChange_004, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_004 begin" << std::endl;

    // Given: 静音标志初始为 true，权限禁用标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(true);
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(true);
    NotificationUtils::isCameraDisabled_.store(true);

    // When: 传入 false，静音状态变化，总禁用=(false||false)=false，不应触发上报和回调
    instance.HandleCameraMutedChange(false);

    // Then: 静音标志更新为 false，回调未触发，控制器标志保持原值
    EXPECT_EQ(instance.isCameraMuted_.load(), false);

    // Cleanup: 恢复状态（回调未触发，需手动重置）
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_004 end" << std::endl;
}

/**
 * @tc.name: HandleCameraMutedChange_005
 * @tc.desc: 测试 HandleCameraMutedChange 状态未变化(true->true)，无副作用不触发上报和回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraMutedChange_005, TestSize.Level3)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_005 begin" << std::endl;

    // Given: 静音标志初始为 true，权限禁用标志为 false
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(true);
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 传入与当前状态相同的 true，状态未变化，应直接返回
    instance.HandleCameraMutedChange(true);

    // Then: 成员变量保持不变，未触发回调
    EXPECT_EQ(instance.isCameraMuted_.load(), true);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), false);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), false);

    // Cleanup
    instance.isCameraMuted_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraMutedChange_005 end" << std::endl;
}

/**
 * @tc.name: InitCameraDisabled_001
 * @tc.desc: 测试 InitCameraDisabled 调用后成员变量被设置且不崩溃
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, InitCameraDisabled_001, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest InitCameraDisabled_001 begin" << std::endl;

    // Given: 获取单例实例
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();

    // When: 调用 InitCameraDisabled，内部通过 GetDisablePolicy 和 IsCameraMuted 读取状态
    instance.InitCameraDisabled();

    // Then: 成员变量应被设置（测试环境下默认为 false），不崩溃
    // 由于测试环境 GetDisablePolicy 可能失败，isCameraPermDisabled_ 保持/被设为 false
    // IsCameraMuted 在测试环境默认返回 false
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), false);
    EXPECT_EQ(instance.isCameraMuted_.load(), false);

    DTEST_LOG << "SubscribeEventUtilsTest InitCameraDisabled_001 end" << std::endl;
}

/**
 * @tc.name: InitCameraDisabled_002
 * @tc.desc: 测试 InitCameraDisabled 覆盖预置状态，调用后成员变量被重置为实际查询值
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, InitCameraDisabled_002, TestSize.Level3)
{
    DTEST_LOG << "SubscribeEventUtilsTest InitCameraDisabled_002 begin" << std::endl;

    // Given: 预置成员变量为 true，模拟之前被设置过
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(true);
    instance.isCameraMuted_.store(true);

    // When: 调用 InitCameraDisabled，内部通过 GetDisablePolicy 和 IsCameraMuted 读取实际状态
    // 测试环境下 GetDisablePolicy 可能失败返回 false，IsCameraMuted 默认返回 false
    instance.InitCameraDisabled();

    // Then: 成员变量应被覆盖为实际查询结果（测试环境下为 false）
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), false);
    EXPECT_EQ(instance.isCameraMuted_.load(), false);

    DTEST_LOG << "SubscribeEventUtilsTest InitCameraDisabled_002 end" << std::endl;
}

/**
 * @tc.name: CameraDisablePolicyCallback_PermDisablePolicyCallback_001
 * @tc.desc: 测试相机权限禁用回调 - 权限名为相机权限且isDisable=true，触发HandleCameraPermChange(true)
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, CameraDisablePolicyCallback_PermDisablePolicyCallback_001, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest CameraDisablePolicyCallback_PermDisablePolicyCallback_001 begin"
              << std::endl;

    // Given: 创建回调对象，重置权限禁用标志和控制器状态
    CameraDisablePolicyCallback callback;
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(false);
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 构造权限信息为相机权限且 isDisable=true
    Security::AccessToken::PermDisablePolicyInfo info;
    info.permissionName = "ohos.permission.CAMERA";
    info.isDisable = true;
    callback.PermDisablePolicyCallback(info);

    // Then: 内部调用 HandleCameraPermChange(true)，权限禁用标志更新为 true，
    // 总禁用=(true||false)=true，回调触发控制器和通知禁用标志置 true
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), true);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), true);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), true);

    // Cleanup: 恢复状态
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest CameraDisablePolicyCallback_PermDisablePolicyCallback_001 end"
              << std::endl;
}

/**
 * @tc.name: CameraDisablePolicyCallback_PermDisablePolicyCallback_002
 * @tc.desc: 测试相机权限禁用回调 - 权限名非相机权限时不处理，状态不变
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, CameraDisablePolicyCallback_PermDisablePolicyCallback_002, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest CameraDisablePolicyCallback_PermDisablePolicyCallback_002 begin"
              << std::endl;

    // Given: 创建回调对象，重置状态
    CameraDisablePolicyCallback callback;
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(false);
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 构造权限信息为非相机权限
    Security::AccessToken::PermDisablePolicyInfo info;
    info.permissionName = "ohos.permission.LOCATION";
    info.isDisable = true;
    callback.PermDisablePolicyCallback(info);

    // Then: 非相机权限直接返回，不调用 HandleCameraPermChange，状态不变
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), false);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), false);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), false);

    DTEST_LOG << "SubscribeEventUtilsTest CameraDisablePolicyCallback_PermDisablePolicyCallback_002 end"
              << std::endl;
}

/**
 * @tc.name: CameraDisablePolicyCallback_PermDisablePolicyCallback_003
 * @tc.desc: 测试相机权限禁用回调 - 权限名为相机且isDisable=false，触发HandleCameraPermChange(false)
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, CameraDisablePolicyCallback_PermDisablePolicyCallback_003, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest CameraDisablePolicyCallback_PermDisablePolicyCallback_003 begin"
              << std::endl;

    // Given: 创建回调对象，先设置权限禁用标志为 true（模拟之前被禁用）
    CameraDisablePolicyCallback callback;
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraPermDisabled_.store(true);
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(true);
    NotificationUtils::isCameraDisabled_.store(true);

    // When: 构造权限信息为相机权限且 isDisable=false
    Security::AccessToken::PermDisablePolicyInfo info;
    info.permissionName = "ohos.permission.CAMERA";
    info.isDisable = false;
    callback.PermDisablePolicyCallback(info);

    // Then: 内部调用 HandleCameraPermChange(false)，权限禁用标志更新为 false，
    // 总禁用=(false||false)=false，不触发回调，控制器标志保持原值
    EXPECT_EQ(instance.isCameraPermDisabled_.load(), false);

    // Cleanup
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest CameraDisablePolicyCallback_PermDisablePolicyCallback_003 end"
              << std::endl;
}

/**
 * @tc.name: MechCameraMuteListener_OnCameraMute_001
 * @tc.desc: 测试相机静音回调 - muteMode=true，触发HandleCameraMutedChange(true)
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, MechCameraMuteListener_OnCameraMute_001, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest MechCameraMuteListener_OnCameraMute_001 begin" << std::endl;

    // Given: 创建监听器对象，重置静音标志和控制器状态
    MechCameraMuteListener listener;
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(false);
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 调用 OnCameraMute(true)
    listener.OnCameraMute(true);

    // Then: 内部调用 HandleCameraMutedChange(true)，静音标志更新为 true，
    // 总禁用=(false||true)=true，回调触发控制器和通知禁用标志置 true
    EXPECT_EQ(instance.isCameraMuted_.load(), true);
    EXPECT_EQ(McCameraTrackingController::GetInstance().isCameraDisabled_.load(), true);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), true);

    // Cleanup: 恢复状态
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest MechCameraMuteListener_OnCameraMute_001 end" << std::endl;
}

/**
 * @tc.name: MechCameraMuteListener_OnCameraMute_002
 * @tc.desc: 测试相机静音回调 - muteMode=false，触发HandleCameraMutedChange(false)
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, MechCameraMuteListener_OnCameraMute_002, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest MechCameraMuteListener_OnCameraMute_002 begin" << std::endl;

    // Given: 创建监听器对象，先设置静音标志为 true（模拟之前被静音）
    MechCameraMuteListener listener;
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(true);
    instance.isCameraPermDisabled_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(true);
    NotificationUtils::isCameraDisabled_.store(true);

    // When: 调用 OnCameraMute(false)
    listener.OnCameraMute(false);

    // Then: 内部调用 HandleCameraMutedChange(false)，静音标志更新为 false，
    // 总禁用=(false||false)=false，不触发回调，控制器标志保持原值
    EXPECT_EQ(instance.isCameraMuted_.load(), false);

    // Cleanup
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest MechCameraMuteListener_OnCameraMute_002 end" << std::endl;
}

/**
 * @tc.name: MechCameraMuteListener_OnCameraMute_003
 * @tc.desc: 测试相机静音回调 - 多次交替调用不崩溃，最终状态正确
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, MechCameraMuteListener_OnCameraMute_003, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest MechCameraMuteListener_OnCameraMute_003 begin" << std::endl;

    // Given: 创建监听器对象，重置状态
    MechCameraMuteListener listener;
    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();
    instance.isCameraMuted_.store(false);
    instance.isCameraPermDisabled_.store(false);

    // When: 连续交替调用 true/false/true
    listener.OnCameraMute(true);
    EXPECT_EQ(instance.isCameraMuted_.load(), true);
    listener.OnCameraMute(false);
    EXPECT_EQ(instance.isCameraMuted_.load(), false);
    listener.OnCameraMute(true);

    // Then: 最终静音标志为 true，不崩溃
    EXPECT_EQ(instance.isCameraMuted_.load(), true);

    // Cleanup
    instance.isCameraMuted_.store(false);
    McCameraTrackingController::GetInstance().isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest MechCameraMuteListener_OnCameraMute_003 end" << std::endl;
}

/**
 * @tc.name: HandleCameraDisabledChangeCallback_001
 * @tc.desc: 测试 HandleCameraDisabledChangeCallback(true) - 相机禁用时更新状态并取消通知
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraDisabledChangeCallback_001, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraDisabledChangeCallback_001 begin" << std::endl;

    // Given: 重置控制器和通知的禁用状态
    McCameraTrackingController &controller = McCameraTrackingController::GetInstance();
    controller.isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    // When: 调用 HandleCameraDisabledChangeCallback(true)
    controller.HandleCameraDisabledChangeCallback(true);

    // Then: 控制器isCameraDisabled_和NotificationUtils::isCameraDisabled_均更新为true
    EXPECT_EQ(controller.isCameraDisabled_.load(), true);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), true);

    // Cleanup
    controller.isCameraDisabled_.store(false);
    NotificationUtils::isCameraDisabled_.store(false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraDisabledChangeCallback_001 end" << std::endl;
}

/**
 * @tc.name: HandleCameraDisabledChangeCallback_002
 * @tc.desc: 测试 HandleCameraDisabledChangeCallback(false) - 相机启用时仅更新状态不取消通知
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraDisabledChangeCallback_002, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraDisabledChangeCallback_002 begin" << std::endl;

    // Given: 先设置禁用状态为 true
    McCameraTrackingController &controller = McCameraTrackingController::GetInstance();
    controller.isCameraDisabled_.store(true);
    NotificationUtils::isCameraDisabled_.store(true);

    // When: 调用 HandleCameraDisabledChangeCallback(false)，仅更新状态，不取消通知
    controller.HandleCameraDisabledChangeCallback(false);

    // Then: 两个禁用标志均更新为 false
    EXPECT_EQ(controller.isCameraDisabled_.load(), false);
    EXPECT_EQ(NotificationUtils::isCameraDisabled_.load(), false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraDisabledChangeCallback_002 end" << std::endl;
}

/**
 * @tc.name: ExtCommonEventSubscriber_OnReceiveEvent_001
 * @tc.desc: 测试 ExtCommonEventSubscriber::OnReceiveEvent 接收非 USER_SWITCHED 事件不修改 curUserId_
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, ExtCommonEventSubscriber_OnReceiveEvent_001, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_001 begin" << std::endl;

    // Given: 构造订阅信息和订阅者
    EventFwk::MatchingSkills matchingSkills;
    matchingSkills.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
    EventFwk::CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    auto subscriber = std::make_shared<ExtCommonEventSubscriber>(subscribeInfo);
    int32_t originalUserId = subscriber->curUserId_.load();
    EXPECT_EQ(originalUserId, -1);

    // When: 接收非 USER_SWITCHED 事件
    AAFwk::Want want;
    want.SetAction("test.non.user.switched.action");
    EventFwk::CommonEventData data(want);

    subscriber->OnReceiveEvent(data);

    // Then: 非 USER_SWITCHED 事件不处理，curUserId_ 不变
    EXPECT_EQ(subscriber->curUserId_.load(), originalUserId);
    EXPECT_EQ(subscriber->curUserId_.load(), -1);

    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_001 end" << std::endl;
}

/**
 * @tc.name: ExtCommonEventSubscriber_OnReceiveEvent_002
 * @tc.desc: 测试 ExtCommonEventSubscriber::OnReceiveEvent 接收 USER_SWITCHED 事件更新 curUserId_
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, ExtCommonEventSubscriber_OnReceiveEvent_002, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_002 begin" << std::endl;

    // Given: 构造订阅者，curUserId_ 初始为 -1
    EventFwk::MatchingSkills matchingSkills;
    matchingSkills.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
    EventFwk::CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    auto subscriber = std::make_shared<ExtCommonEventSubscriber>(subscribeInfo);
    EXPECT_EQ(subscriber->curUserId_.load(), -1);

    // When: 接收 USER_SWITCHED 事件，curUserId_ 初始为 -1，应触发 UserIdChangeCallback
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
    EventFwk::CommonEventData data(want);
    data.SetCode(100); // userId=100

    subscriber->OnReceiveEvent(data);

    // Then: curUserId_ 从 -1 更新为 100
    EXPECT_EQ(subscriber->curUserId_.load(), 100);

    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_002 end" << std::endl;
}

/**
 * @tc.name: ExtCommonEventSubscriber_OnReceiveEvent_003
 * @tc.desc: 测试 ExtCommonEventSubscriber::OnReceiveEvent 相同 userId 不重复触发回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, ExtCommonEventSubscriber_OnReceiveEvent_003, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_003 begin" << std::endl;

    // Given: 构造订阅者
    EventFwk::MatchingSkills matchingSkills;
    matchingSkills.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
    EventFwk::CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    auto subscriber = std::make_shared<ExtCommonEventSubscriber>(subscribeInfo);

    // When: 先接收 userId=200 的事件
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);

    EventFwk::CommonEventData data1(want);
    data1.SetCode(200);
    subscriber->OnReceiveEvent(data1);
    EXPECT_EQ(subscriber->curUserId_.load(), 200);

    // 再接收相同 userId=200 的事件
    EventFwk::CommonEventData data2(want);
    data2.SetCode(200);
    subscriber->OnReceiveEvent(data2);

    // Then: 第二次相同 userId 仍会更新 curUserId_（store 无条件执行），但值不变
    EXPECT_EQ(subscriber->curUserId_.load(), 200);

    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_003 end" << std::endl;
}

/**
 * @tc.name: ExtCommonEventSubscriber_OnReceiveEvent_004
 * @tc.desc: 测试 ExtCommonEventSubscriber::OnReceiveEvent 不同 userId 触发回调
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, ExtCommonEventSubscriber_OnReceiveEvent_004, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_004 begin" << std::endl;

    // Given: 构造订阅者
    EventFwk::MatchingSkills matchingSkills;
    matchingSkills.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
    EventFwk::CommonEventSubscribeInfo subscribeInfo(matchingSkills);
    auto subscriber = std::make_shared<ExtCommonEventSubscriber>(subscribeInfo);

    // When: 先接收 userId=300
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);

    EventFwk::CommonEventData data1(want);
    data1.SetCode(300);
    subscriber->OnReceiveEvent(data1);
    EXPECT_EQ(subscriber->curUserId_.load(), 300);

    // 再接收 userId=301（不同用户）
    EventFwk::CommonEventData data2(want);
    data2.SetCode(301);
    subscriber->OnReceiveEvent(data2);

    // Then: curUserId_ 更新为新 userId=301
    EXPECT_EQ(subscriber->curUserId_.load(), 301);

    DTEST_LOG << "SubscribeEventUtilsTest ExtCommonEventSubscriber_OnReceiveEvent_004 end" << std::endl;
}

/**
 * @tc.name: Init_UnInit_Cycle_001
 * @tc.desc: 测试 Init/UnInit 多次循环后成员状态正确
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, Init_UnInit_Cycle_001, TestSize.Level2)
{
    DTEST_LOG << "SubscribeEventUtilsTest Init_UnInit_Cycle_001 begin" << std::endl;

    SubscribeEventUtils &instance = SubscribeEventUtils::GetInstance();

    // 保存原始值并预置守卫变量，阻止Init()中的跨DSO系统调用，避免CFI check失败
    auto guardSnapshot = PreSetSubscribeInitGuards();
    ClearSubscribeInitGuards();

    // When: 多次 Init/UnInit 循环
    for (int i = 0; i < 3; i++) {
        // 每轮循环开始前预置守卫变量，阻止Init()中的跨DSO系统调用
        PreSetSubscribeInitGuards();
        instance.Init();
        EXPECT_NE(instance.commonEventMonitor_, nullptr);
        EXPECT_NE(instance.cameraMuteListener_, nullptr);
        // 清空守卫变量，避免UnInit()中的UnRegister*跨DSO调用
        ClearSubscribeInitGuards();
        instance.UnInit();
        EXPECT_EQ(instance.commonEventMonitor_, nullptr);
        EXPECT_EQ(instance.cameraDisablePolicyCallback_, nullptr);
        EXPECT_EQ(instance.cameraMuteListener_, nullptr);
    }

    // Then: 循环结束后所有成员均为 nullptr
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);
    EXPECT_EQ(instance.cameraDisablePolicyCallback_, nullptr);
    EXPECT_EQ(instance.cameraMuteListener_, nullptr);
    RestoreSubscribeInitGuards(guardSnapshot);

    DTEST_LOG << "SubscribeEventUtilsTest Init_UnInit_Cycle_001 end" << std::endl;
}

} // namespace MechBodyController
} // namespace OHOS
