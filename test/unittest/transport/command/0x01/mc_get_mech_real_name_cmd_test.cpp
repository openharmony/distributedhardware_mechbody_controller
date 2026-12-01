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
#include "mc_get_mech_real_name_cmd.h"
#include "mc_command_factory.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS {
namespace MechBodyController {

class TestGetMechRealNameCmd : public testing::Test {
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

HWTEST_F(TestGetMechRealNameCmd, Constructor_Default, TestSize.Level1)
{
    // Given: 无参数
    // When: 构造命令对象
    GetMechRealNameCmd cmd;

    // Then: 验证命令参数正确初始化
    EXPECT_EQ(cmd.GetCmdSet(), 0x02);
    EXPECT_EQ(cmd.GetCmdId(), 0x02);
    EXPECT_EQ(cmd.GetReqSize(), 3);
    EXPECT_EQ(cmd.GetRspSize(), 23);
}

HWTEST_F(TestGetMechRealNameCmd, Marshal_Normal, TestSize.Level1)
{
    // Given: 默认构造的命令对象
    GetMechRealNameCmd cmd;

    // When: 执行序列化
    auto buffer = cmd.Marshal();

    // Then: 验证返回非空buffer且大小正确
    EXPECT_NE(buffer, nullptr);
    EXPECT_GE(buffer->Size(), 5);
}

HWTEST_F(TestGetMechRealNameCmd, TriggerResponse_WithCallback, TestSize.Level1)
{
    // Given: 准备命令对象并设置回调
    GetMechRealNameCmd cmd;
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });

    // 准备响应数据: result=0, resultType=0x06, resultLength=10, name="TestDevice"
    auto data = std::make_shared<MechDataBuffer>(25);
    data->AppendUint8(0x02); // cmdSet
    data->AppendUint8(0x02); // cmdId
    data->AppendUint8(0);    // result
    data->AppendUint8(0x06); // resultType = CMD_GET_MECH_NAME_TYPE
    data->AppendUint8(10);   // resultLength
    const char* testName = "TestDevice";
    for (int i = 0; i < 10; i++) {
        data->AppendUint8(testName[i]);
    }

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证回调被触发，realName_和result_正确设置
    EXPECT_TRUE(callbackTriggered);
    EXPECT_EQ(cmd.GetResult(), 0);
    EXPECT_EQ(cmd.GetParams(), "TestDevice");
}

HWTEST_F(TestGetMechRealNameCmd, TriggerResponse_WithoutCallback, TestSize.Level1)
{
    // Given: 准备命令对象但不设置回调
    GetMechRealNameCmd cmd;
    bool callbackTriggered = false;

    // 准备响应数据
    auto data = std::make_shared<MechDataBuffer>(25);
    data->AppendUint8(0x02); // cmdSet
    data->AppendUint8(0x02); // cmdId
    data->AppendUint8(0);    // result
    data->AppendUint8(0x06); // resultType = CMD_GET_MECH_NAME_TYPE
    data->AppendUint8(10);   // resultLength
    const char* testName = "TestDevice";
    for (int i = 0; i < 10; i++) {
        data->AppendUint8(testName[i]);
    }

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证程序正常执行，realName_和result_正确设置
    EXPECT_FALSE(callbackTriggered);
    EXPECT_EQ(cmd.GetResult(), 0);
    EXPECT_EQ(cmd.GetParams(), "TestDevice");
}

HWTEST_F(TestGetMechRealNameCmd, GetParams_Normal, TestSize.Level1)
{
    // Given: 准备命令对象并设置realName_
    GetMechRealNameCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(25);
    data->AppendUint8(0x02);
    data->AppendUint8(0x02);
    data->AppendUint8(0);
    data->AppendUint8(0x06);
    data->AppendUint8(10);
    const char* testName = "TestDevice";
    for (int i = 0; i < 10; i++) {
        data->AppendUint8(testName[i]);
    }
    cmd.TriggerResponse(data);

    // When: 获取参数
    std::string params = cmd.GetParams();

    // Then: 验证参数正确
    EXPECT_EQ(params, "TestDevice");
}

HWTEST_F(TestGetMechRealNameCmd, GetResult_Normal, TestSize.Level1)
{
    // Given: 准备命令对象并设置result_
    GetMechRealNameCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(25);
    data->AppendUint8(0x02);
    data->AppendUint8(0x02);
    data->AppendUint8(0);
    data->AppendUint8(0x06);
    data->AppendUint8(10);
    const char* testName = "TestDevice";
    for (int i = 0; i < 10; i++) {
        data->AppendUint8(testName[i]);
    }
    cmd.TriggerResponse(data);

    // When: 获取结果
    uint8_t result = cmd.GetResult();

    // Then: 验证结果正确
    EXPECT_EQ(result, 0);
}

// 边界场景测试

HWTEST_F(TestGetMechRealNameCmd, TriggerResponse_EmptyName, TestSize.Level1)
{
    // Given: 准备命令对象，响应数据中nameLength=0
    GetMechRealNameCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(15);
    data->AppendUint8(0x02);
    data->AppendUint8(0x02);
    data->AppendUint8(0);
    data->AppendUint8(0x06);
    data->AppendUint8(0);    // resultLength = 0

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证realName_为空字符串
    EXPECT_EQ(cmd.GetParams(), "");
}

// 异常场景测试

HWTEST_F(TestGetMechRealNameCmd, TriggerResponse_NullData, TestSize.Level1)
{
    // Given: 准备命令对象
    GetMechRealNameCmd cmd;
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });

    std::shared_ptr<MechDataBuffer> data = nullptr;

    // When: 触发响应，传入nullptr
    cmd.TriggerResponse(data);

    // Then: 验证回调未被触发
    EXPECT_EQ(data, nullptr);
    EXPECT_FALSE(callbackTriggered);
}

HWTEST_F(TestGetMechRealNameCmd, TriggerResponse_InvalidResultType, TestSize.Level1)
{
    // Given: 准备命令对象，响应数据中resultType不匹配
    GetMechRealNameCmd cmd;
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });

    auto data = std::make_shared<MechDataBuffer>(15);
    data->AppendUint8(0x02);
    data->AppendUint8(0x02);
    data->AppendUint8(0);
    data->AppendUint8(0xFF); // resultType != CMD_GET_MECH_NAME_TYPE (0x06)
    data->AppendUint8(10);

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证回调未被触发
    EXPECT_FALSE(callbackTriggered);
}

// 极端值测试

HWTEST_F(TestGetMechRealNameCmd, TriggerResponse_ResultMax, TestSize.Level1)
{
    // Given: 准备命令对象，响应数据中result_为最大值255
    GetMechRealNameCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(25);
    data->AppendUint8(0x02);
    data->AppendUint8(0x02);
    data->AppendUint8(255); // result = UINT8_MAX
    data->AppendUint8(0x06);
    data->AppendUint8(10);
    const char* testName = "TestDevice";
    for (int i = 0; i < 10; i++) {
        data->AppendUint8(testName[i]);
    }

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证result_为255
    EXPECT_EQ(cmd.GetResult(), 255);
}

HWTEST_F(TestGetMechRealNameCmd, TriggerResponse_MaxLengthName, TestSize.Level1)
{
    // Given: 准备命令对象，响应数据中nameLength为20（最大值）
    GetMechRealNameCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(35);
    data->AppendUint8(0x02);
    data->AppendUint8(0x02);
    data->AppendUint8(0);
    data->AppendUint8(0x06);
    data->AppendUint8(20); // resultLength = 20
    const char* testName = "12345678901234567890"; // 20字符
    for (int i = 0; i < 20; i++) {
        data->AppendUint8(testName[i]);
    }

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证realName_为20字符的字符串
    EXPECT_EQ(cmd.GetParams(), "12345678901234567890");
}

} // namespace MechBodyController
} // namespace OHOS