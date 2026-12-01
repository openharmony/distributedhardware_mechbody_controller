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
#include "mc_set_mech_device_pairing_info_cmd.h"
#include "mechbody_controller_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace MechBodyController {

class TestSetMechDevicePairingInfoCmd : public testing::Test {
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

// Constructor test

HWTEST_F(TestSetMechDevicePairingInfoCmd, Constructor_Normal, TestSize.Level1)
{
    // Given: deviceIdentifier参数为正常值
    uint32_t deviceIdentifier = 0x12345678;

    // When: 构造SetMechDevicePairingInfoCmd对象
    SetMechDevicePairingInfoCmd cmd(deviceIdentifier);

    // Then: 验证各字段正确初始化
    EXPECT_EQ(cmd.GetCmdSet(), 0x01);
    EXPECT_EQ(cmd.GetCmdId(), 0x05);
    EXPECT_EQ(cmd.GetReqSize(), 4);
    EXPECT_EQ(cmd.GetRspSize(), 1);
    EXPECT_EQ(cmd.NeedResponse(), true);
    EXPECT_EQ(cmd.GetTimeoutMs(), MECHBODY_MSG_TIMEOUT);
    EXPECT_EQ(cmd.GetResult(), 0);
}

// Marshal tests

HWTEST_F(TestSetMechDevicePairingInfoCmd, Marshal_Success, TestSize.Level1)
{
    // Given: 准备命令对象
    uint32_t deviceIdentifier = 0x12345678;
    SetMechDevicePairingInfoCmd cmd(deviceIdentifier);

    // When: 执行序列化
    auto buffer = cmd.Marshal();

    // Then: 验证返回非空buffer且大小正确(reqSize_ + BIT_OFFSET_2 = 4 + 2 = 6)
    EXPECT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Size(), 6);

    // 验证buffer中的序列化内容
    uint8_t cmdSet = 0;
    uint8_t cmdId = 0;
    uint32_t identifier = 0;
    EXPECT_EQ(buffer->ReadUint8(0, cmdSet), ERR_OK);
    EXPECT_EQ(buffer->ReadUint8(1, cmdId), ERR_OK);
    EXPECT_EQ(buffer->ReadUint32(2, identifier), ERR_OK);
    EXPECT_EQ(cmdSet, 0x01);
    EXPECT_EQ(cmdId, 0x05);
    EXPECT_EQ(identifier, 0x12345678);
}

HWTEST_F(TestSetMechDevicePairingInfoCmd, Marshal_AppendUint32FailsDueToSmallReqSize, TestSize.Level1)
{
    // Given: 构造命令对象并将reqSize_设置为1，使buffer容量不足以容纳AppendUint32
    SetMechDevicePairingInfoCmd cmd(0x12345678);
    cmd.reqSize_ = 1;

    // When: 执行序列化，buffer容量为1+2=3字节，不足以写入AppendUint32(需4字节)
    auto buffer = cmd.Marshal();

    // Then: AppendUint32失败导致CHECK_ERR_RETURN_VALUE返回nullptr
    EXPECT_EQ(buffer, nullptr);
}

// TriggerResponse tests

HWTEST_F(TestSetMechDevicePairingInfoCmd, TriggerResponse_NullData, TestSize.Level1)
{
    // Given: 准备命令对象，传入nullptr数据
    SetMechDevicePairingInfoCmd cmd(0x12345678);
    std::shared_ptr<MechDataBuffer> data = nullptr;

    // When: 触发响应，传入nullptr
    cmd.TriggerResponse(data);

    // Then: 程序正常执行，result_保持初始值0
    EXPECT_EQ(cmd.GetResult(), 0);
}

HWTEST_F(TestSetMechDevicePairingInfoCmd, TriggerResponse_ReadUint8Fails, TestSize.Level1)
{
    // Given: 准备命令对象，构造一个容量不足以读取result_的buffer
    // ReadUint8在offset=BIT_OFFSET_2=2处读取，需要rangeLength_ >= 3
    // 构造capacity=2的buffer，写入2字节后rangeLength_=2，ReadUint8(2, result_)会失败
    SetMechDevicePairingInfoCmd cmd(0x12345678);
    auto data = std::make_shared<MechDataBuffer>(2);
    data->AppendUint8(0x01);
    data->AppendUint8(0x05);

    // When: 触发响应，data非空但ReadUint8因rangeLength不足而失败
    cmd.TriggerResponse(data);

    // Then: CHECK_ERR_RETURN提前返回，result_保持初始值0
    EXPECT_EQ(cmd.GetResult(), 0);
}

HWTEST_F(TestSetMechDevicePairingInfoCmd, TriggerResponse_WithCallback, TestSize.Level1)
{
    // Given: 准备命令对象并设置响应回调
    SetMechDevicePairingInfoCmd cmd(0x12345678);
    bool callbackTriggered = false;
    cmd.SetResponseCallback([&callbackTriggered]() {
        callbackTriggered = true;
    });

    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x01);
    data->AppendUint8(0x05);
    data->AppendUint8(0x00);

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 回调被触发且result_正确设置
    EXPECT_TRUE(callbackTriggered);
    EXPECT_EQ(cmd.GetResult(), 0x00);
}

HWTEST_F(TestSetMechDevicePairingInfoCmd, TriggerResponse_WithoutCallback, TestSize.Level1)
{
    // Given: 准备命令对象，不设置响应回调
    SetMechDevicePairingInfoCmd cmd(0x12345678);
    bool callbackTriggered = false;

    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x01);
    data->AppendUint8(0x05);
    data->AppendUint8(0x01);

    // When: 触发响应
    cmd.TriggerResponse(data);

    // Then: 回调未触发但result_正确设置
    EXPECT_FALSE(callbackTriggered);
    EXPECT_EQ(cmd.GetResult(), 0x01);
}

// GetResult tests

HWTEST_F(TestSetMechDevicePairingInfoCmd, GetResult_InitialValue, TestSize.Level1)
{
    // Given: 构造命令对象
    SetMechDevicePairingInfoCmd cmd(0x12345678);

    // When: 获取初始result值
    uint8_t result = cmd.GetResult();

    // Then: 初始值为0
    EXPECT_EQ(result, 0);
}

HWTEST_F(TestSetMechDevicePairingInfoCmd, GetResult_AfterTriggerResponse, TestSize.Level1)
{
    // Given: 构造命令对象并触发响应
    SetMechDevicePairingInfoCmd cmd(0x12345678);
    auto data = std::make_shared<MechDataBuffer>(10);
    data->AppendUint8(0x01);
    data->AppendUint8(0x05);
    data->AppendUint8(0x02);

    // When: 触发响应设置result_值
    cmd.TriggerResponse(data);

    // Then: GetResult返回TriggerResponse中读取的值
    EXPECT_EQ(cmd.GetResult(), 0x02);
}

} // namespace MechBodyController
} // namespace OHOS
