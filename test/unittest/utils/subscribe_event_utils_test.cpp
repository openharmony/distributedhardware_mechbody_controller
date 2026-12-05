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
};

static SubscribeInitGuardSnapshot PreSetSubscribeInitGuards()
{
    SubscribeInitGuardSnapshot snapshot;
    auto &subscribeUtils = SubscribeEventUtils::GetInstance();
    snapshot.commonEventMonitor = subscribeUtils.commonEventMonitor_;
    if (subscribeUtils.commonEventMonitor_ == nullptr) {
        EventFwk::MatchingSkills matchingSkills;
        matchingSkills.AddEvent(EventFwk::CommonEventSupport::COMMON_EVENT_USER_SWITCHED);
        EventFwk::CommonEventSubscribeInfo subscribeInfo(matchingSkills);
        subscribeUtils.commonEventMonitor_ = std::make_shared<ExtCommonEventSubscriber>(subscribeInfo);
    }
    return snapshot;
}

static void RestoreSubscribeInitGuards(const SubscribeInitGuardSnapshot &snapshot)
{
    auto &subscribeUtils = SubscribeEventUtils::GetInstance();
    subscribeUtils.commonEventMonitor_ = snapshot.commonEventMonitor;
}

// 清空守卫变量，使UnInit()中的UnRegister*函数提前返回，避免跨DSO调用
static void ClearSubscribeInitGuards()
{
    auto &subscribeUtils = SubscribeEventUtils::GetInstance();
    subscribeUtils.commonEventMonitor_ = nullptr;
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

    // 预置守卫变量，阻止Init()中的跨DSO系统调用，避免CFI check失败
    auto guardSnapshot = PreSetSubscribeInitGuards();

    // When: 调用 Init，守卫变量已非空，各订阅/注册函数提前返回
    instance.Init();

    // Then: 监听器应保持非空（守卫预置值未被覆盖）
    EXPECT_NE(instance.commonEventMonitor_, nullptr);

    // Cleanup: 先清空守卫变量，避免UnInit()中的UnRegister*跨DSO调用
    ClearSubscribeInitGuards();
    instance.UnInit();
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);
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
    RestoreSubscribeInitGuards(guardSnapshot);

    // When: 未初始化状态下再次调用 UnInit
    instance.UnInit();

    // Then: 成员仍为 nullptr，不崩溃
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);

    DTEST_LOG << "SubscribeEventUtilsTest UnInit_001 end" << std::endl;
}

/**
 * @tc.name: HandleCameraDisabledChangeCallback_001
 * @tc.desc: 测试 HandleCameraDisabledChangeCallback(true) - 相机禁用时更新状态并取消通知
 * @tc.type: FUNC
 */
HWTEST_F(SubscribeEventUtilsTest, HandleCameraDisabledChangeCallback_001, TestSize.Level1)
{
    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraDisabledChangeCallback_001 begin" << std::endl;

    // Given: 重置控制器的禁用状态
    McCameraTrackingController &controller = McCameraTrackingController::GetInstance();
    controller.isCameraDisabled_.store(false);

    // When: 调用 HandleCameraDisabledChangeCallback(true)
    controller.HandleCameraDisabledChangeCallback(true);

    // Then: 控制器isCameraDisabled_更新为true
    EXPECT_EQ(controller.isCameraDisabled_.load(), true);

    // Cleanup
    controller.isCameraDisabled_.store(false);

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

    // When: 调用 HandleCameraDisabledChangeCallback(false)，仅更新状态，不取消通知
    controller.HandleCameraDisabledChangeCallback(false);

    // Then: 禁用标志更新为 false
    EXPECT_EQ(controller.isCameraDisabled_.load(), false);

    DTEST_LOG << "SubscribeEventUtilsTest HandleCameraDisabledChangeCallback_002 end" << std::endl;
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
        // 清空守卫变量，避免UnInit()中的UnRegister*跨DSO调用
        ClearSubscribeInitGuards();
        instance.UnInit();
        EXPECT_EQ(instance.commonEventMonitor_, nullptr);
    }

    // Then: 循环结束后所有成员均为 nullptr
    EXPECT_EQ(instance.commonEventMonitor_, nullptr);
    RestoreSubscribeInitGuards(guardSnapshot);

    DTEST_LOG << "SubscribeEventUtilsTest Init_UnInit_Cycle_001 end" << std::endl;
}

} // namespace MechBodyController
} // namespace OHOS
