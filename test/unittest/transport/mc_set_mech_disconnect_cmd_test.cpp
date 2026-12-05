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
#include "mc_set_mech_disconnect_cmd.h"
#include "mc_command_factory.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

class TestSetMechDisconnectCmd : public testing::Test {
public:
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

// 正常场景测试

HWTEST_F(TestSetMechDisconnectCmd, Constructor_Reason_Normal, TestSize.Level1)
{
    // Given: reason参数为正常值5
    uint8_t reason = 5;

    // When: 构造命令对象
    SetMechDisconnectCmd cmd(reason);

    // Then: 验证命令参数正确初始化
    EXPECT_EQ(cmd.GetCmdSet(), 0x01);
    EXPECT_EQ(cmd.GetCmdId(), 0x04);
    EXPECT_EQ(cmd.GetReqSize(), 3);
    EXPECT_EQ(cmd.GetRspSize(), 1);
    EXPECT_EQ(cmd.NeedResponse(), true);
}

HWTEST_F(TestSetMechDisconnectCmd, Marshal_Normal, TestSize.Level1)
{
    // Given: 准备命令对象
    SetMechDisconnectCmd cmd(5);

    // When: 执行序列化
    auto buffer = cmd.Marshal();

    // Then: 验证返回非空buffer且大小正确
    EXPECT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Size(), 3);

    // 验证buffer中的数据内容
    uint8_t cmdSet = 0;
    uint8_t cmdId = 0;
    uint8_t reason = 0;
    EXPECT_EQ(buffer->ReadUint8(0, cmdSet), ERR_OK);
    EXPECT_EQ(buffer->ReadUint8(1, cmdId), ERR_OK);
    EXPECT_EQ(buffer->ReadUint8(2, reason), ERR_OK);
    EXPECT_EQ(cmdSet, 0x01);
    EXPECT_EQ(cmdId, 0x04);
    EXPECT_EQ(reason, 5);
}

HWTEST_F(TestSetMechDisconnectCmd, TriggerResponse_WithCallback, TestSize.Level1)
{
    // Given: 准备命令对象并设置回调
    SetMechDisconnectCmd cmd(5);
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });

    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x01); // cmdSet
    data->AppendUint8(0x04); // cmdId
    data->AppendUint8(0x00); // result = 0

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证回调被触发且result_正确设置
    EXPECT_TRUE(callbackTriggered);
    EXPECT_EQ(cmd.GetResult(), 0x00);
}

HWTEST_F(TestSetMechDisconnectCmd, TriggerResponse_WithoutCallback, TestSize.Level1)
{
    // Given: 准备命令对象但不设置回调
    SetMechDisconnectCmd cmd(5);
    bool callbackTriggered = false;

    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x01); // cmdSet
    data->AppendUint8(0x04); // cmdId
    data->AppendUint8(0x00); // result = 0

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证程序正常执行，回调未触发且result_正确设置
    EXPECT_FALSE(callbackTriggered);
    EXPECT_EQ(cmd.GetResult(), 0x00);
}

// 异常场景测试

HWTEST_F(TestSetMechDisconnectCmd, TriggerResponse_NullData, TestSize.Level1)
{
    // Given: 准备命令对象
    SetMechDisconnectCmd cmd(5);
    std::shared_ptr<MechDataBuffer> data = nullptr;

    // When: 触发响应，传入nullptr
    cmd.TriggerResponse(data);

    // Then: 验证程序正常执行，result_保持初始值0
    EXPECT_EQ(cmd.GetResult(), 0);
}

// 其他测试

HWTEST_F(TestSetMechDisconnectCmd, GetResult_Normal, TestSize.Level1)
{
    // Given: 准备命令对象
    SetMechDisconnectCmd cmd(5);

    // When: 先获取初始结果
    uint8_t initialResult = cmd.GetResult();
    EXPECT_EQ(initialResult, 0);

    // 触发响应设置result_值
    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x01); // cmdSet
    data->AppendUint8(0x04); // cmdId
    data->AppendUint8(0x01); // result = 1
    cmd.TriggerResponse(data);

    // Then: 验证GetResult返回TriggerResponse设置的值
    uint8_t result = cmd.GetResult();
    EXPECT_EQ(result, 0x01);
}

} // namespace MechBodyController
} // namespace OHOS