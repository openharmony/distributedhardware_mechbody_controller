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

#include "mc_wheel_set_mech_relative_position_cmd.h"
#include "mc_command_factory.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

class WheelSetMechRelativePositionCmdTest : public testing::Test {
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
 * @tc.name  : WheelSetMechRelativePositionCmd_Constructor_001
 * @tc.number: WheelSetMechRelativePositionCmd_Constructor_001
 * @tc.desc  : Test constructor with single point.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Constructor_001, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x22);
    EXPECT_EQ(cmd.GetTaskId(), 1001);
    EXPECT_EQ(cmd.GetParams().size(), 1);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_Constructor_002
 * @tc.number: WheelSetMechRelativePositionCmd_Constructor_002
 * @tc.desc  : Test constructor with multiple points.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Constructor_002, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}, {150, 250}, {200, 300}};
    WheelSetMechRelativePositionCmd cmd(1002, params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x22);
    EXPECT_EQ(cmd.GetTaskId(), 1002);
    EXPECT_EQ(cmd.GetParams().size(), 3);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_Constructor_003
 * @tc.number: WheelSetMechRelativePositionCmd_Constructor_003
 * @tc.desc  : Test constructor with points exceeding max size.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Constructor_003, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params;
    for (int i = 0; i < 11; i++) {
        params.push_back({static_cast<int16_t>(i * 10), static_cast<int16_t>(i * 20)});
    }
    WheelSetMechRelativePositionCmd cmd(1003, params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x22);
    EXPECT_EQ(cmd.GetTaskId(), 1003);
    // When params.size() > CMD_MAX_POINT_SIZE, reqSize_ should not be updated
    EXPECT_NE(cmd.GetReqSize(), 6);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_Constructor_004
 * @tc.number: WheelSetMechRelativePositionCmd_Constructor_004
 * @tc.desc  : Test constructor with empty params.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Constructor_004, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params;
    WheelSetMechRelativePositionCmd cmd(1004, params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x22);
    EXPECT_EQ(cmd.GetTaskId(), 1004);
    EXPECT_EQ(cmd.GetParams().size(), 0);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_Constructor_005
 * @tc.number: WheelSetMechRelativePositionCmd_Constructor_005
 * @tc.desc  : Test constructor with max points (10).
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Constructor_005, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params;
    for (int i = 0; i < 10; i++) {
        params.push_back({static_cast<int16_t>(i * 10), static_cast<int16_t>(i * 20)});
    }
    WheelSetMechRelativePositionCmd cmd(1005, params);
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x22);
    EXPECT_EQ(cmd.GetTaskId(), 1005);
    EXPECT_EQ(cmd.GetParams().size(), 10);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_Marshal_001
 * @tc.number: WheelSetMechRelativePositionCmd_Marshal_001
 * @tc.desc  : Test Marshal with single point.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Marshal_001, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_GE(buffer->Size(), 10);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_Marshal_002
 * @tc.number: WheelSetMechRelativePositionCmd_Marshal_002
 * @tc.desc  : Test Marshal with multiple points.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Marshal_002, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}, {150, 250}, {200, 300}};
    WheelSetMechRelativePositionCmd cmd(1002, params);
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_GE(buffer->Size(), 18);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_Marshal_003
 * @tc.number: WheelSetMechRelativePositionCmd_Marshal_003
 * @tc.desc  : Test Marshal with empty params.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_Marshal_003, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params;
    WheelSetMechRelativePositionCmd cmd(1004, params);
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_NE(buffer->Size(), 8);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_TriggerResponse_001
 * @tc.number: WheelSetMechRelativePositionCmd_TriggerResponse_001
 * @tc.desc  : Test TriggerResponse with nullptr data.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_TriggerResponse_001, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    uint16_t initialTaskId = cmd.GetTaskId();
    uint8_t initialErrCode = cmd.GetErrCode();
    cmd.TriggerResponse(nullptr);
    EXPECT_EQ(cmd.GetTaskId(), initialTaskId);
    EXPECT_EQ(cmd.GetErrCode(), initialErrCode);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_TriggerResponse_002
 * @tc.number: WheelSetMechRelativePositionCmd_TriggerResponse_002
 * @tc.desc  : Test TriggerResponse with insufficient data size.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_TriggerResponse_002, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    uint16_t initialTaskId = cmd.GetTaskId();
    uint8_t initialErrCode = cmd.GetErrCode();
    auto buffer = std::make_shared<MechDataBuffer>(1);
    ASSERT_NE(buffer, nullptr);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetTaskId(), initialTaskId);
    EXPECT_EQ(cmd.GetErrCode(), initialErrCode);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_TriggerResponse_003
 * @tc.number: WheelSetMechRelativePositionCmd_TriggerResponse_003
 * @tc.desc  : Test TriggerResponse with normal data and no callback.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_TriggerResponse_003, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x22);
    buffer->AppendUint16(1001);
    buffer->AppendUint8(0);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendInt16(200);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetTaskId(), 1001);
    EXPECT_EQ(cmd.GetErrCode(), 0);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_TriggerResponse_004
 * @tc.number: WheelSetMechRelativePositionCmd_TriggerResponse_004
 * @tc.desc  : Test TriggerResponse with normal data and callback.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_TriggerResponse_004, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1002, params);
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x22);
    buffer->AppendUint16(1002);
    buffer->AppendUint8(1);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendInt16(200);
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetTaskId(), 1002);
    EXPECT_EQ(cmd.GetErrCode(), 1);
    EXPECT_TRUE(callbackTriggered);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_TriggerResponse_005
 * @tc.number: WheelSetMechRelativePositionCmd_TriggerResponse_005
 * @tc.desc  : Test TriggerResponse with error code.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_TriggerResponse_005, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}, {150, 250}};
    WheelSetMechRelativePositionCmd cmd(1003, params);
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x22);
    buffer->AppendUint16(1003);
    buffer->AppendUint8(0xFF);
    buffer->AppendUint8(2);
    buffer->AppendInt16(100);
    buffer->AppendInt16(200);
    buffer->AppendInt16(150);
    buffer->AppendInt16(250);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetTaskId(), 1003);
    EXPECT_EQ(cmd.GetErrCode(), 0xFF);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_GetParams_001
 * @tc.number: WheelSetMechRelativePositionCmd_GetParams_001
 * @tc.desc  : Test GetParams function.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_GetParams_001, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}, {150, 250}, {200, 300}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    const auto& result = cmd.GetParams();
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0].xCoordinates, 100);
    EXPECT_EQ(result[0].yCoordinates, 200);
    EXPECT_EQ(result[1].xCoordinates, 150);
    EXPECT_EQ(result[1].yCoordinates, 250);
    EXPECT_EQ(result[2].xCoordinates, 200);
    EXPECT_EQ(result[2].yCoordinates, 300);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_GetTaskId_001
 * @tc.number: WheelSetMechRelativePositionCmd_GetTaskId_001
 * @tc.desc  : Test GetTaskId function.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_GetTaskId_001, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    EXPECT_EQ(cmd.GetTaskId(), 1001);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_GetTaskId_002
 * @tc.number: WheelSetMechRelativePositionCmd_GetTaskId_002
 * @tc.desc  : Test GetTaskId function with different value.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_GetTaskId_002, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(65535, params);
    EXPECT_EQ(cmd.GetTaskId(), 65535);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_GetErrCode_001
 * @tc.number: WheelSetMechRelativePositionCmd_GetErrCode_001
 * @tc.desc  : Test GetErrCode function.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_GetErrCode_001, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x22);
    buffer->AppendUint16(1001);
    buffer->AppendUint8(0xAB);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendInt16(200);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetErrCode(), 0xAB);
}

/**
 * @tc.name  : WheelSetMechRelativePositionCmd_GetErrCode_002
 * @tc.number: WheelSetMechRelativePositionCmd_GetErrCode_002
 * @tc.desc  : Test GetErrCode function with zero.
 */
HWTEST_F(WheelSetMechRelativePositionCmdTest, WheelSetMechRelativePositionCmd_GetErrCode_002, TestSize.Level1)
{
    std::vector<WheelPositionInfo> params = {{100, 200}};
    WheelSetMechRelativePositionCmd cmd(1001, params);
    EXPECT_EQ(cmd.GetErrCode(), 0);
}

} // namespace MechBodyController
} // namespace OHOS