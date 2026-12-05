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

#include "mc_wheel_set_mech_rotation_to_base_cmd.h"
#include "mc_command_factory.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

class WheelSetMechRotationToBaseCmdTest : public testing::Test {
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
 * @tc.name  : WheelSetMechRotationToBaseCmd_Constructor_001
 * @tc.number: WheelSetMechRotationToBaseCmd_Constructor_001
 * @tc.desc  : Test constructor with normal parameters.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_Constructor_001, TestSize.Level1)
{
    RotateToBaseParam params(100, 5000, 1000, 1.5f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x20);
    EXPECT_EQ(cmd.GetReqSize(), 11);
    EXPECT_EQ(cmd.GetRspSize(), 3);

    const auto& cmdParams = cmd.GetParams();
    EXPECT_EQ(cmdParams.taskId, 100);
    EXPECT_EQ(cmdParams.reservedFlags, 0);
    EXPECT_EQ(cmdParams.rotateTime, 5000);
    EXPECT_EQ(cmdParams.forwardSpeed, 1000);
    EXPECT_FLOAT_EQ(cmdParams.turningSpeed, 1.5f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_Constructor_002
 * @tc.number: WheelSetMechRotationToBaseCmd_Constructor_002
 * @tc.desc  : Test constructor with minimum values.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_Constructor_002, TestSize.Level1)
{
    RotateToBaseParam params(0, 0, 0, 0.0f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x20);
    EXPECT_EQ(cmd.GetReqSize(), 11);
    EXPECT_EQ(cmd.GetRspSize(), 3);

    const auto& cmdParams = cmd.GetParams();
    EXPECT_EQ(cmdParams.taskId, 0);
    EXPECT_EQ(cmdParams.rotateTime, 0);
    EXPECT_EQ(cmdParams.forwardSpeed, 0);
    EXPECT_FLOAT_EQ(cmdParams.turningSpeed, 0.0f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_Constructor_003
 * @tc.number: WheelSetMechRotationToBaseCmd_Constructor_003
 * @tc.desc  : Test constructor with maximum values.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_Constructor_003, TestSize.Level1)
{
    RotateToBaseParam params(UINT16_MAX, UINT16_MAX, INT16_MAX, 100.0f);
    params.reservedFlags = UINT8_MAX;

    WheelSetMechRotationToBaseCmd cmd(params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x20);
    EXPECT_EQ(cmd.GetReqSize(), 11);
    EXPECT_EQ(cmd.GetRspSize(), 3);

    const auto& cmdParams = cmd.GetParams();
    EXPECT_EQ(cmdParams.taskId, UINT16_MAX);
    EXPECT_EQ(cmdParams.reservedFlags, UINT8_MAX);
    EXPECT_EQ(cmdParams.rotateTime, UINT16_MAX);
    EXPECT_EQ(cmdParams.forwardSpeed, INT16_MAX);
    EXPECT_FLOAT_EQ(cmdParams.turningSpeed, 100.0f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_Constructor_004
 * @tc.number: WheelSetMechRotationToBaseCmd_Constructor_004
 * @tc.desc  : Test constructor with negative forward speed.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_Constructor_004, TestSize.Level1)
{
    RotateToBaseParam params(200, 3000, -1000, -1.5f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x20);
    EXPECT_EQ(cmd.GetReqSize(), 11);
    EXPECT_EQ(cmd.GetRspSize(), 3);

    const auto& cmdParams = cmd.GetParams();
    EXPECT_EQ(cmdParams.forwardSpeed, -1000);
    EXPECT_FLOAT_EQ(cmdParams.turningSpeed, -1.5f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_Marshal_001
 * @tc.number: WheelSetMechRotationToBaseCmd_Marshal_001
 * @tc.desc  : Test Marshal function with normal parameters.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_Marshal_001, TestSize.Level1)
{
    RotateToBaseParam params(100, 5000, 1000, 1.5f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Size(), 13);

    uint8_t cmdSet = 0;
    uint8_t cmdId = 0;
    uint16_t taskId = 0;
    uint8_t reservedFlags = 0;
    uint16_t rotateTime = 0;
    int16_t forwardSpeed = 0;
    float turningSpeed = 0.0f;
    EXPECT_EQ(buffer->ReadUint8(0, cmdSet), 0);
    EXPECT_EQ(buffer->ReadUint8(1, cmdId), 0);
    EXPECT_EQ(buffer->ReadUint16(2, taskId), 0);
    EXPECT_EQ(buffer->ReadUint8(4, reservedFlags), 0);
    EXPECT_EQ(buffer->ReadUint16(5, rotateTime), 0);
    EXPECT_EQ(buffer->ReadInt16(7, forwardSpeed), 0);
    EXPECT_EQ(buffer->ReadFloat(9, turningSpeed), 0);

    EXPECT_EQ(cmdSet, 0x03);
    EXPECT_EQ(cmdId, 0x20);
    EXPECT_EQ(taskId, 100);
    EXPECT_EQ(reservedFlags, 0);
    EXPECT_EQ(rotateTime, 5000);
    EXPECT_EQ(forwardSpeed, 1000);
    EXPECT_FLOAT_EQ(turningSpeed, 1.5f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_Marshal_002
 * @tc.number: WheelSetMechRotationToBaseCmd_Marshal_002
 * @tc.desc  : Test Marshal function with zero values.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_Marshal_002, TestSize.Level1)
{
    RotateToBaseParam params(0, 0, 0, 0.0f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Size(), 13);

    uint8_t cmdSet = 0;
    uint8_t cmdId = 0;
    uint16_t taskId = 1;
    uint8_t reservedFlags = 1;
    uint16_t rotateTime = 1;
    int16_t forwardSpeed = 1;
    float turningSpeed = 1.0f;
    EXPECT_EQ(buffer->ReadUint8(0, cmdSet), 0);
    EXPECT_EQ(buffer->ReadUint8(1, cmdId), 0);
    EXPECT_EQ(buffer->ReadUint16(2, taskId), 0);
    EXPECT_EQ(buffer->ReadUint8(4, reservedFlags), 0);
    EXPECT_EQ(buffer->ReadUint16(5, rotateTime), 0);
    EXPECT_EQ(buffer->ReadInt16(7, forwardSpeed), 0);
    EXPECT_EQ(buffer->ReadFloat(9, turningSpeed), 0);

    EXPECT_EQ(cmdSet, 0x03);
    EXPECT_EQ(cmdId, 0x20);
    EXPECT_EQ(taskId, 0);
    EXPECT_EQ(reservedFlags, 0);
    EXPECT_EQ(rotateTime, 0);
    EXPECT_EQ(forwardSpeed, 0);
    EXPECT_FLOAT_EQ(turningSpeed, 0.0f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_Marshal_003
 * @tc.number: WheelSetMechRotationToBaseCmd_Marshal_003
 * @tc.desc  : Test Marshal function with negative values.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_Marshal_003, TestSize.Level1)
{
    RotateToBaseParam params(300, 4000, -500, -2.0f);
    params.reservedFlags = 1;

    WheelSetMechRotationToBaseCmd cmd(params);
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Size(), 13);

    uint8_t cmdSet = 0;
    uint8_t cmdId = 0;
    uint16_t taskId = 0;
    uint8_t reservedFlags = 0;
    uint16_t rotateTime = 0;
    int16_t forwardSpeed = 0;
    float turningSpeed = 0.0f;
    EXPECT_EQ(buffer->ReadUint8(0, cmdSet), 0);
    EXPECT_EQ(buffer->ReadUint8(1, cmdId), 0);
    EXPECT_EQ(buffer->ReadUint16(2, taskId), 0);
    EXPECT_EQ(buffer->ReadUint8(4, reservedFlags), 0);
    EXPECT_EQ(buffer->ReadUint16(5, rotateTime), 0);
    EXPECT_EQ(buffer->ReadInt16(7, forwardSpeed), 0);
    EXPECT_EQ(buffer->ReadFloat(9, turningSpeed), 0);

    EXPECT_EQ(cmdSet, 0x03);
    EXPECT_EQ(cmdId, 0x20);
    EXPECT_EQ(taskId, 300);
    EXPECT_EQ(reservedFlags, 1);
    EXPECT_EQ(rotateTime, 4000);
    EXPECT_EQ(forwardSpeed, -500);
    EXPECT_FLOAT_EQ(turningSpeed, -2.0f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_TriggerResponse_001
 * @tc.number: WheelSetMechRotationToBaseCmd_TriggerResponse_001
 * @tc.desc  : Test TriggerResponse with nullptr data.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_TriggerResponse_001, TestSize.Level1)
{
    RotateToBaseParam params(100, 5000, 1000, 1.5f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    uint8_t initialResult = cmd.GetResult();
    cmd.TriggerResponse(nullptr);
    EXPECT_EQ(cmd.GetResult(), initialResult);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_TriggerResponse_002
 * @tc.number: WheelSetMechRotationToBaseCmd_TriggerResponse_002
 * @tc.desc  : Test TriggerResponse with insufficient data size.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_TriggerResponse_002, TestSize.Level1)
{
    RotateToBaseParam params(200, 3000, 800, 1.0f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    uint8_t initialResult = cmd.GetResult();
    auto buffer = std::make_shared<MechDataBuffer>(1);
    ASSERT_NE(buffer, nullptr);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), initialResult);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_TriggerResponse_003
 * @tc.number: WheelSetMechRotationToBaseCmd_TriggerResponse_003
 * @tc.desc  : Test TriggerResponse with normal data and no callback.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_TriggerResponse_003, TestSize.Level1)
{
    RotateToBaseParam params(300, 6000, 1200, 2.0f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x20);
    buffer->AppendUint16(300);
    buffer->AppendUint8(1);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), 1);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_TriggerResponse_004
 * @tc.number: WheelSetMechRotationToBaseCmd_TriggerResponse_004
 * @tc.desc  : Test TriggerResponse with normal data and callback.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_TriggerResponse_004, TestSize.Level1)
{
    RotateToBaseParam params(400, 7000, 1500, 2.5f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x20);
    buffer->AppendUint16(400);
    buffer->AppendUint8(0);
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), 0);
    EXPECT_TRUE(callbackTriggered);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_TriggerResponse_005
 * @tc.number: WheelSetMechRotationToBaseCmd_TriggerResponse_005
 * @tc.desc  : Test TriggerResponse with error code.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_TriggerResponse_005, TestSize.Level1)
{
    RotateToBaseParam params(500, 8000, 2000, 3.0f);
    params.reservedFlags = 0;

    WheelSetMechRotationToBaseCmd cmd(params);
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x20);
    buffer->AppendUint16(500);
    buffer->AppendUint8(255);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), 255);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_GetParams_001
 * @tc.number: WheelSetMechRotationToBaseCmd_GetParams_001
 * @tc.desc  : Test GetParams returns a stable const reference to the internal params.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_GetParams_001, TestSize.Level1)
{
    RotateToBaseParam params(600, 9000, 2500, 3.5f);
    params.reservedFlags = 1;

    WheelSetMechRotationToBaseCmd cmd(params);
    const auto& cmdParams1 = cmd.GetParams();
    const auto& cmdParams2 = cmd.GetParams();
    EXPECT_EQ(&cmdParams1, &cmdParams2);
    EXPECT_EQ(cmdParams1.taskId, 600);
    EXPECT_EQ(cmdParams1.reservedFlags, 1);
    EXPECT_EQ(cmdParams1.rotateTime, 9000);
    EXPECT_EQ(cmdParams1.forwardSpeed, 2500);
    EXPECT_FLOAT_EQ(cmdParams1.turningSpeed, 3.5f);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_GetResult_001
 * @tc.number: WheelSetMechRotationToBaseCmd_GetResult_001
 * @tc.desc  : Test GetResult stays at initial value after TriggerResponse with invalid data.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_GetResult_001, TestSize.Level1)
{
    RotateToBaseParam params(700, 10000, 3000, 4.0f);
    params.reservedFlags = 0;

    // Given: 构造命令对象，result_ 初始值为 0
    WheelSetMechRotationToBaseCmd cmd(params);
    ASSERT_EQ(cmd.GetResult(), 0);

    // When: 使用 nullptr 调用 TriggerResponse（无效输入，应提前返回不修改 result_）
    cmd.TriggerResponse(nullptr);

    // Then: result_ 仍为初始值 0，验证失败路径不产生副作用
    EXPECT_EQ(cmd.GetResult(), 0);
}

/**
 * @tc.name  : WheelSetMechRotationToBaseCmd_GetResult_002
 * @tc.number: WheelSetMechRotationToBaseCmd_GetResult_002
 * @tc.desc  : Test GetResult reflects latest TriggerResponse value after multiple responses.
 */
HWTEST_F(WheelSetMechRotationToBaseCmdTest, WheelSetMechRotationToBaseCmd_GetResult_002, TestSize.Level1)
{
    RotateToBaseParam params(800, 11000, 3500, 4.5f);
    params.reservedFlags = 0;

    // Given: 构造命令对象，result_ 初始值为 0
    WheelSetMechRotationToBaseCmd cmd(params);
    EXPECT_EQ(cmd.GetResult(), 0);

    // When: 第一次 TriggerResponse 设置 result_ 为 1
    auto buffer1 = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer1, nullptr);
    buffer1->AppendUint8(0x03);
    buffer1->AppendUint8(0x20);
    buffer1->AppendUint16(800);
    buffer1->AppendUint8(1);
    cmd.TriggerResponse(buffer1);
    ASSERT_EQ(cmd.GetResult(), 1);

    // Then: 第二次 TriggerResponse 设置 result_ 为 0，GetResult 应反映最新值而非首次值
    auto buffer2 = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer2, nullptr);
    buffer2->AppendUint8(0x03);
    buffer2->AppendUint8(0x20);
    buffer2->AppendUint16(800);
    buffer2->AppendUint8(0);
    cmd.TriggerResponse(buffer2);
    EXPECT_EQ(cmd.GetResult(), 0);
}

} // namespace MechBodyController
} // namespace OHOS