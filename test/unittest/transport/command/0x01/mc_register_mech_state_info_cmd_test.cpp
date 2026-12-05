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


#include "mc_register_mech_state_info_cmd.h"
#include "mc_command_factory.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

class TestRegisterMechStateInfoCmd : public testing::Test {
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

HWTEST_F(TestRegisterMechStateInfoCmd, Constructor_Default, TestSize.Level1)
{
    // Given: 无参数
    // When: 构造命令对象
    RegisterMechStateInfoCmd cmd;

    // Then: 验证命令参数正确初始化
    EXPECT_EQ(cmd.GetCmdSet(), 0x02);
    EXPECT_EQ(cmd.GetCmdId(), 0x41);
    EXPECT_EQ(cmd.GetReqSize(), 0);
    EXPECT_EQ(cmd.GetRspSize(), 0);
}

HWTEST_F(TestRegisterMechStateInfoCmd, Marshal_Normal, TestSize.Level1)
{
    // Given: 默认构造的命令对象
    RegisterMechStateInfoCmd cmd;

    // When: 执行序列化
    auto buffer = cmd.Marshal();

    // Then: 验证返回非空buffer且大小正确
    EXPECT_NE(buffer, nullptr);
    EXPECT_GE(buffer->Size(), 2);
}

HWTEST_F(TestRegisterMechStateInfoCmd, Unmarshal_Normal, TestSize.Level1)
{
    // Given: 准备命令对象和有效数据
    RegisterMechStateInfoCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(10);

    // 写入数据: cmdSet(1) + cmdId(1) + mechMode(1) + isCaptureVertical(1) + isPhoneOn(1) = 5字节
    // 额外填充以满足size >= 7的要求
    data->AppendUint8(0x02); // cmdSet
    data->AppendUint8(0x41); // cmdId
    data->AppendUint8(1);    // mechMode
    data->AppendUint8(1);    // isCaptureVertical = true
    data->AppendUint8(1);    // isPhoneOn = true
    data->AppendUint8(0);    // 填充
    data->AppendUint8(0);    // 填充

    // When: 执行反序列化
    bool result = cmd.Unmarshal(data);

    // Then: 验证返回true且info_正确设置
    EXPECT_TRUE(result);
    const MechStateInfo& info = cmd.GetInfo();
    EXPECT_EQ(info.mechMode, static_cast<MechMode>(1));
    EXPECT_EQ(info.isCaptureVertical, true);
    EXPECT_EQ(info.isPhoneOn, true);
}

HWTEST_F(TestRegisterMechStateInfoCmd, TriggerResponse_WithCallback, TestSize.Level1)
{
    // Given: 准备命令对象并设置回调
    RegisterMechStateInfoCmd cmd;
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });

    auto data = std::make_shared<MechDataBuffer>(10);

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证回调被触发
    EXPECT_TRUE(callbackTriggered);
}

HWTEST_F(TestRegisterMechStateInfoCmd, TriggerResponse_WithoutCallback, TestSize.Level1)
{
    // Given: 准备命令对象但不设置回调
    RegisterMechStateInfoCmd cmd;
    bool callbackTriggered = false;

    auto data = std::make_shared<MechDataBuffer>(10);

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 验证程序正常执行，回调未触发
    EXPECT_FALSE(callbackTriggered);
}

HWTEST_F(TestRegisterMechStateInfoCmd, GetInfo_Normal, TestSize.Level1)
{
    // Given: 准备命令对象并设置info_
    RegisterMechStateInfoCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x02);
    data->AppendUint8(0x41);
    data->AppendUint8(1);
    data->AppendUint8(1);
    data->AppendUint8(1);
    data->AppendUint8(0);
    data->AppendUint8(0);
    cmd.Unmarshal(data);

    // When: 获取info
    const MechStateInfo& info = cmd.GetInfo();

    // Then: 验证info_正确返回
    EXPECT_EQ(info.mechMode, static_cast<MechMode>(1));
    EXPECT_EQ(info.isCaptureVertical, true);
    EXPECT_EQ(info.isPhoneOn, true);
}

HWTEST_F(TestRegisterMechStateInfoCmd, GetResult_Normal, TestSize.Level1)
{
    // Given: 准备命令对象
    RegisterMechStateInfoCmd cmd;

    // When: 获取结果
    uint8_t result = cmd.GetResult();

    // Then: 验证结果为0
    EXPECT_EQ(result, 0);
}

// 边界场景测试

HWTEST_F(TestRegisterMechStateInfoCmd, Unmarshal_SizeBoundary_MinValid, TestSize.Level1)
{
    // Given: 准备命令对象和最小有效size的buffer（size=7）
    RegisterMechStateInfoCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(7);
    data->AppendUint8(0x02);
    data->AppendUint8(0x41);
    data->AppendUint8(1);
    data->AppendUint8(1);
    data->AppendUint8(1);
    data->AppendUint8(0);
    data->AppendUint8(0);

    // When: 执行反序列化
    bool result = cmd.Unmarshal(data);

    // Then: 验证返回true
    EXPECT_TRUE(result);
}

HWTEST_F(TestRegisterMechStateInfoCmd, Unmarshal_SizeBoundary_BelowMin, TestSize.Level1)
{
    // Given: 准备命令对象和size=6的buffer（小于最小值7）
    RegisterMechStateInfoCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(6);
    data->AppendUint8(0x02);
    data->AppendUint8(0x41);
    data->AppendUint8(1);
    data->AppendUint8(1);
    data->AppendUint8(1);
    data->AppendUint8(0);

    // When: 执行反序列化
    bool result = cmd.Unmarshal(data);

    // Then: 验证返回false
    EXPECT_FALSE(result);
}

// 异常场景测试

HWTEST_F(TestRegisterMechStateInfoCmd, Unmarshal_NullData, TestSize.Level1)
{
    // Given: 准备命令对象
    RegisterMechStateInfoCmd cmd;
    std::shared_ptr<MechDataBuffer> data = nullptr;

    // When: 执行反序列化，传入nullptr
    bool result = cmd.Unmarshal(data);

    // Then: 验证返回false
    EXPECT_FALSE(result);
}

// 极端值测试

HWTEST_F(TestRegisterMechStateInfoCmd, Unmarshal_ExtremeValues, TestSize.Level1)
{
    // Given: 准备命令对象和包含极端值的buffer
    RegisterMechStateInfoCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x02); // cmdSet
    data->AppendUint8(0x41); // cmdId
    data->AppendUint8(255);  // mechMode = UINT8_MAX
    data->AppendUint8(255);  // isCaptureVertical = 255 (应为false)
    data->AppendUint8(255);  // isPhoneOn = 255 (应为false)
    data->AppendUint8(0);    // 填充
    data->AppendUint8(0);    // 填充

    // When: 执行反序列化
    bool result = cmd.Unmarshal(data);

    // Then: 验证返回true且极端值正确处理
    EXPECT_TRUE(result);
    const MechStateInfo& info = cmd.GetInfo();
    EXPECT_EQ(info.mechMode, static_cast<MechMode>(255));
    EXPECT_EQ(info.isCaptureVertical, false); // 255 != BIT_1, 所以是false
    EXPECT_EQ(info.isPhoneOn, false);         // 255 != BIT_1, 所以是false
}

HWTEST_F(TestRegisterMechStateInfoCmd, Unmarshal_BoolValues_ZeroAndOne, TestSize.Level1)
{
    // Given: 准备命令对象，测试布尔值为0和1的情况
    RegisterMechStateInfoCmd cmd;
    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x02); // cmdSet
    data->AppendUint8(0x41); // cmdId
    data->AppendUint8(0);    // mechMode
    data->AppendUint8(0);    // isCaptureVertical = 0 (false)
    data->AppendUint8(1);    // isPhoneOn = 1 (true)
    data->AppendUint8(0);    // 填充
    data->AppendUint8(0);    // 填充

    // When: 执行反序列化
    bool result = cmd.Unmarshal(data);

    // Then: 验证返回true且布尔值正确处理
    EXPECT_TRUE(result);
    const MechStateInfo& info = cmd.GetInfo();
    EXPECT_EQ(info.mechMode, static_cast<MechMode>(0));
    EXPECT_EQ(info.isCaptureVertical, false); // 0 != BIT_1, 所以是false
    EXPECT_EQ(info.isPhoneOn, true);          // 1 == BIT_1, 所以是true
}

} // namespace MechBodyController
} // namespace OHOS