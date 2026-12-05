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

#include <gtest/gtest.h>
#include <memory>

#include "mc_wheel_get_mech_capability_info_cmd.h"
#include "mc_command_factory.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

class WheelGetMechCapabilityInfoCmdTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    void SetUp()
    {
    }

    void TearDown()
    {
    }
};

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_Constructor_001
 * @tc.number: WheelGetMechCapabilityInfoCmd_Constructor_001
 * @tc.desc  : Test constructor initialization.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_Constructor_001, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x00);
    EXPECT_EQ(cmd.GetReqSize(), 2);
    EXPECT_EQ(cmd.GetRspSize(), 20);
}

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_Marshal_001
 * @tc.number: WheelGetMechCapabilityInfoCmd_Marshal_001
 * @tc.desc  : Test Marshal function with normal flow.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_Marshal_001, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Size(), 2);

    uint8_t cmdSet = 0;
    uint8_t cmdId = 0;
    EXPECT_EQ(buffer->ReadUint8(0, cmdSet), ERR_OK);
    EXPECT_EQ(buffer->ReadUint8(1, cmdId), ERR_OK);
    EXPECT_EQ(cmdSet, 0x03);
    EXPECT_EQ(cmdId, 0x00);
}

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_TriggerResponse_001
 * @tc.number: WheelGetMechCapabilityInfoCmd_TriggerResponse_001
 * @tc.desc  : Test TriggerResponse with nullptr data.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_TriggerResponse_001, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    uint8_t initialResult = cmd.GetResult();
    cmd.TriggerResponse(nullptr);
    EXPECT_EQ(cmd.GetResult(), initialResult);
}

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_TriggerResponse_002
 * @tc.number: WheelGetMechCapabilityInfoCmd_TriggerResponse_002
 * @tc.desc  : Test TriggerResponse with insufficient data size.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_TriggerResponse_002, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    uint8_t initialResult = cmd.GetResult();
    auto buffer = std::make_shared<MechDataBuffer>(1);
    ASSERT_NE(buffer, nullptr);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), initialResult);
}

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_TriggerResponse_003
 * @tc.number: WheelGetMechCapabilityInfoCmd_TriggerResponse_003
 * @tc.desc  : Test TriggerResponse with normal data and no callback.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_TriggerResponse_003, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(30);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x00);
    buffer->AppendUint8(1);
    buffer->AppendUint8(0x1F);
    buffer->AppendUint8(0);
    buffer->AppendUint8(10);
    buffer->AppendUint8(3);
    buffer->AppendUint8(0);
    buffer->AppendInt16(100);
    buffer->AppendInt16(50);
    buffer->AppendInt16(30);
    buffer->AppendInt16(80);
    buffer->AppendFloat(3.14f);
    buffer->AppendUint16(1000);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), 1);
}

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_TriggerResponse_004
 * @tc.number: WheelGetMechCapabilityInfoCmd_TriggerResponse_004
 * @tc.desc  : Test TriggerResponse with normal data and callback.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_TriggerResponse_004, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(30);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x00);
    buffer->AppendUint8(1);
    buffer->AppendUint8(0x1F);
    buffer->AppendUint8(0);
    buffer->AppendUint8(10);
    buffer->AppendUint8(3);
    buffer->AppendUint8(0);
    buffer->AppendInt16(100);
    buffer->AppendInt16(50);
    buffer->AppendInt16(30);
    buffer->AppendInt16(80);
    buffer->AppendFloat(3.14f);
    buffer->AppendUint16(1000);
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), 1);
    EXPECT_TRUE(callbackTriggered);
}

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_TriggerResponse_005
 * @tc.number: WheelGetMechCapabilityInfoCmd_TriggerResponse_005
 * @tc.desc  : Test TriggerResponse with full capability info.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_TriggerResponse_005, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(30);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x00);
    buffer->AppendUint8(0);
    buffer->AppendUint8(0x1F);
    buffer->AppendUint8(0xFF);
    buffer->AppendUint8(5);
    buffer->AppendUint8(7);
    buffer->AppendUint8(0xAA);
    buffer->AppendInt16(200);
    buffer->AppendInt16(100);
    buffer->AppendInt16(60);
    buffer->AppendInt16(150);
    buffer->AppendFloat(6.28f);
    buffer->AppendUint16(2000);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), 0);

    WheelCapabilityInfo params = cmd.GetParams();
    EXPECT_EQ(params.velocityControlCap, 1);
    EXPECT_EQ(params.relativePosSupport, 1);
    EXPECT_EQ(params.chassisCenteringCap, 1);
    EXPECT_EQ(params.followPersonMode, 1);
    EXPECT_EQ(params.tablePatrolMode, 1);
    EXPECT_EQ(params.sequenceCount, 5);
    EXPECT_EQ(params.directionSupport, 7);
    EXPECT_EQ(params.reservedFlags5, 0xAA);
    EXPECT_EQ(params.maxForwardSpeed, 200);
    EXPECT_EQ(params.maxBackwardSpeed, 100);
    EXPECT_EQ(params.maxLateralSpeed, 60);
    EXPECT_EQ(params.maxLinearSpeed, 150);
    EXPECT_FLOAT_EQ(params.maxRotationSpeed, 6.28f);
    EXPECT_EQ(params.maxWheelCtrlTime, 2000);
}

/**
 * @tc.name  : WheelGetMechCapabilityInfoCmd_GetParams_001
 * @tc.number: WheelGetMechCapabilityInfoCmd_GetParams_001
 * @tc.desc  : Test GetParams function.
 */
HWTEST_F(WheelGetMechCapabilityInfoCmdTest, WheelGetMechCapabilityInfoCmd_GetParams_001, TestSize.Level1)
{
    WheelGetMechCapabilityInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(30);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x00);
    buffer->AppendUint8(1);
    buffer->AppendUint8(0x0F);
    buffer->AppendUint8(0);
    buffer->AppendUint8(8);
    buffer->AppendUint8(2);
    buffer->AppendUint8(0);
    buffer->AppendInt16(150);
    buffer->AppendInt16(75);
    buffer->AppendInt16(45);
    buffer->AppendInt16(120);
    buffer->AppendFloat(2.5f);
    buffer->AppendUint16(1500);
    cmd.TriggerResponse(buffer);
    WheelCapabilityInfo params = cmd.GetParams();
    EXPECT_EQ(params.velocityControlCap, 1);
    EXPECT_EQ(params.relativePosSupport, 1);
    EXPECT_EQ(params.chassisCenteringCap, 1);
    EXPECT_EQ(params.followPersonMode, 1);
    EXPECT_EQ(params.tablePatrolMode, 0);
    EXPECT_EQ(params.sequenceCount, 8);
    EXPECT_EQ(params.directionSupport, 2);
    EXPECT_EQ(params.maxForwardSpeed, 150);
    EXPECT_EQ(params.maxBackwardSpeed, 75);
    EXPECT_EQ(params.maxLateralSpeed, 45);
    EXPECT_EQ(params.maxLinearSpeed, 120);
    EXPECT_FLOAT_EQ(params.maxRotationSpeed, 2.5f);
    EXPECT_EQ(params.maxWheelCtrlTime, 1500);
}

} // namespace MechBodyController
} // namespace OHOS