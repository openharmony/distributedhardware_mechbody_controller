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

#include "mc_register_mech_cliff_info_cmd.h"
#include "mc_command_factory.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

class RegisterMechCliffInfoCmdTest : public testing::Test {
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
 * @tc.name  : RegisterMechCliffInfoCmd_Constructor_001
 * @tc.number: RegisterMechCliffInfoCmd_Constructor_001
 * @tc.desc  : Test constructor initialization.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Constructor_001, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    EXPECT_EQ(cmd.GetCmdSet(), 0x03);
    EXPECT_EQ(cmd.GetCmdId(), 0x40);
    EXPECT_EQ(cmd.GetReqSize(), 0);
    EXPECT_EQ(cmd.GetRspSize(), 0);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Marshal_001
 * @tc.number: RegisterMechCliffInfoCmd_Marshal_001
 * @tc.desc  : Test Marshal function with normal flow.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Marshal_001, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = cmd.Marshal();
    ASSERT_NE(buffer, nullptr);
    EXPECT_GE(buffer->Size(), 2);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_001
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_001
 * @tc.desc  : Test Unmarshal with nullptr data.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_001, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    bool result = cmd.Unmarshal(nullptr);
    EXPECT_FALSE(result);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_002
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_002
 * @tc.desc  : Test Unmarshal with insufficient data size.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_002, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(1);
    ASSERT_NE(buffer, nullptr);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_FALSE(result);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_003
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_003
 * @tc.desc  : Test Unmarshal with cliffNums = 0.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_003, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(0);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_TRUE(result);
    EXPECT_EQ(cmd.GetCliffNums(), 0);
    EXPECT_EQ(cmd.GetCliffs().size(), 0);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_004
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_004
 * @tc.desc  : Test Unmarshal with one cliff info.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_004, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendUint8(0);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_TRUE(result);
    EXPECT_EQ(cmd.GetCliffNums(), 1);
    EXPECT_EQ(cmd.GetCliffs().size(), 1);
    EXPECT_EQ(cmd.GetCliffs()[0].cliffDirection, 100);
    EXPECT_EQ(cmd.GetCliffs()[0].cliffInfoLen, 0);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_005
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_005
 * @tc.desc  : Test Unmarshal with invalid cliffInfoLen.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_005, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendUint8(1);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_TRUE(result);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_006
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_006
 * @tc.desc  : Test Unmarshal with multiple cliff infos.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_006, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(3);
    buffer->AppendInt16(100);
    buffer->AppendUint8(0);
    buffer->AppendInt16(200);
    buffer->AppendUint8(0);
    buffer->AppendInt16(300);
    buffer->AppendUint8(0);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_TRUE(result);
    EXPECT_EQ(cmd.GetCliffNums(), 3);
    EXPECT_EQ(cmd.GetCliffs().size(), 3);
    EXPECT_EQ(cmd.GetCliffs()[0].cliffDirection, 100);
    EXPECT_EQ(cmd.GetCliffs()[1].cliffDirection, 200);
    EXPECT_EQ(cmd.GetCliffs()[2].cliffDirection, 300);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_TriggerResponse_001
 * @tc.number: RegisterMechCliffInfoCmd_TriggerResponse_001
 * @tc.desc  : Test TriggerResponse with nullptr data.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_TriggerResponse_001, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    uint8_t initialResult = cmd.GetResult();
    cmd.TriggerResponse(nullptr);
    EXPECT_EQ(cmd.GetResult(), initialResult);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_TriggerResponse_002
 * @tc.number: RegisterMechCliffInfoCmd_TriggerResponse_002
 * @tc.desc  : Test TriggerResponse with insufficient data size.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_TriggerResponse_002, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    uint8_t initialResult = cmd.GetResult();
    auto buffer = std::make_shared<MechDataBuffer>(1);
    ASSERT_NE(buffer, nullptr);
    cmd.TriggerResponse(buffer);
    EXPECT_EQ(cmd.GetResult(), initialResult);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_TriggerResponse_003
 * @tc.number: RegisterMechCliffInfoCmd_TriggerResponse_003
 * @tc.desc  : Test TriggerResponse with normal data and no callback.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_TriggerResponse_003, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    cmd.TriggerResponse(buffer);
    EXPECT_NE(cmd.GetResult(), 1);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_TriggerResponse_004
 * @tc.number: RegisterMechCliffInfoCmd_TriggerResponse_004
 * @tc.desc  : Test TriggerResponse with normal data and callback.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_TriggerResponse_004, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });
    cmd.TriggerResponse(buffer);
    EXPECT_NE(cmd.GetResult(), 1);
    EXPECT_TRUE(callbackTriggered);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_GetCliffs_001
 * @tc.number: RegisterMechCliffInfoCmd_GetCliffs_001
 * @tc.desc  : Test GetCliffs function.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_GetCliffs_001, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendUint8(0);
    cmd.Unmarshal(buffer);
    std::vector<CliffInfo> cliffs = cmd.GetCliffs();
    EXPECT_EQ(cliffs.size(), 1);
    EXPECT_EQ(cliffs[0].cliffDirection, 100);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_GetCliffNums_001
 * @tc.number: RegisterMechCliffInfoCmd_GetCliffNums_001
 * @tc.desc  : Test GetCliffNums function.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_GetCliffNums_001, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(2);
    buffer->AppendInt16(100);
    buffer->AppendUint8(0);
    buffer->AppendInt16(200);
    buffer->AppendUint8(0);
    cmd.Unmarshal(buffer);
    EXPECT_EQ(cmd.GetCliffNums(), 2);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_GetResult_001
 * @tc.number: RegisterMechCliffInfoCmd_GetResult_001
 * @tc.desc  : Test GetResult function.
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_GetResult_001, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(0);
    cmd.TriggerResponse(buffer);
    EXPECT_NE(cmd.GetResult(), 0);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_007
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_007
 * @tc.desc  : Test Unmarshal with cliffNums > 0 but buffer too small for cliff entries (line 72 TRUE branch).
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_007, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_FALSE(result);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_008
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_008
 * @tc.desc  : Test Unmarshal with cliffInfoLen exceeding remaining buffer size (line 92 TRUE branch).
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_008, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendUint8(5);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_FALSE(result);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_009
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_009
 * @tc.desc  : Test Unmarshal with valid cliff info containing single extra detail (GetCliffDetails success path).
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_009, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendUint8(3);
    buffer->AppendUint8(1);
    buffer->AppendUint8(1);
    buffer->AppendUint8(0xFF);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_TRUE(result);
    EXPECT_EQ(cmd.GetCliffNums(), 1);
    EXPECT_EQ(cmd.GetCliffs().size(), 1);
    EXPECT_EQ(cmd.GetCliffs()[0].cliffDirection, 100);
    EXPECT_EQ(cmd.GetCliffs()[0].cliffInfoLen, 3);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_010
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_010
 * @tc.desc  : Test Unmarshal with cliff info containing multiple extra details (GetCliffDetails loop continuation).
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_010, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(20);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendUint8(5);
    buffer->AppendUint8(1);
    buffer->AppendUint8(1);
    buffer->AppendUint8(0xFF);
    buffer->AppendUint8(2);
    buffer->AppendUint8(0);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_TRUE(result);
    EXPECT_EQ(cmd.GetCliffNums(), 1);
    EXPECT_EQ(cmd.GetCliffs().size(), 1);
    EXPECT_EQ(cmd.GetCliffs()[0].cliffInfoLen, 5);
}

/**
 * @tc.name  : RegisterMechCliffInfoCmd_Unmarshal_011
 * @tc.number: RegisterMechCliffInfoCmd_Unmarshal_011
 * @tc.desc  : Test Unmarshal with cliffInfoLen indicating extra details, but buffer only has space for detailType
 *             not dataLen, triggering GetCliffDetails ReadUint8(dataLen) failure (line 120 TRUE branch).
 */
HWTEST_F(RegisterMechCliffInfoCmdTest, RegisterMechCliffInfoCmd_Unmarshal_011, TestSize.Level1)
{
    RegisterMechCliffInfoCmd cmd;
    auto buffer = std::make_shared<MechDataBuffer>(10);
    ASSERT_NE(buffer, nullptr);
    buffer->AppendUint8(0x03);
    buffer->AppendUint8(0x40);
    buffer->AppendUint8(1);
    buffer->AppendInt16(100);
    buffer->AppendUint8(2);
    buffer->AppendUint8(1);
    bool result = cmd.Unmarshal(buffer);
    EXPECT_TRUE(result);
    EXPECT_EQ(cmd.GetCliffNums(), 1);
    EXPECT_EQ(cmd.GetCliffs().size(), 1);
    EXPECT_EQ(cmd.GetCliffs()[0].cliffInfoLen, 2);
    EXPECT_EQ(cmd.GetCliffs()[0].details.size(), 0);
}
} // namespace MechBodyController
} // namespace OHOS