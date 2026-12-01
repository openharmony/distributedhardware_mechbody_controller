/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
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

#include "register_mech_tracking_enable_cmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include <securec.h>

#include "mc_register_mech_tracking_enable_cmd.h"
#include "mc_data_buffer.h"

namespace OHOS {
namespace MechBodyController {

static constexpr size_t MIN_BUFFER_SIZE = 3;  // BIT_OFFSET_2 + RPT_SIZE = 2 + 1 = 3

static void FuzzRegisterMechTrackingEnableCmd(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    // 测试构造函数
    RegisterMechTrackingEnableCmd cmd;

    // 测试Marshal方法
    auto marshalBuffer = cmd.Marshal();
    if (marshalBuffer != nullptr) {
        (void)marshalBuffer->Size();
    }

    // 测试Unmarshal方法 - 构造测试数据
    bool shouldSetNull = provider.ConsumeBool();
    std::shared_ptr<MechDataBuffer> unmarshalBuffer = nullptr;

    if (!shouldSetNull && size >= MIN_BUFFER_SIZE) {
        // 创建足够大小的缓冲区 (BIT_OFFSET_2 + RPT_SIZE = 2 + 1 = 3)
        unmarshalBuffer = std::make_shared<MechDataBuffer>(MIN_BUFFER_SIZE);
        if (unmarshalBuffer != nullptr) {
            // 设置cmdSet和cmdId
            unmarshalBuffer->AppendUint8(0x02);
            unmarshalBuffer->AppendUint8(0x45);

            // 添加测试数据
            uint8_t isEnabled = provider.ConsumeIntegral<uint8_t>();
            unmarshalBuffer->AppendUint8(isEnabled);

            // 调用Unmarshal
            (void)cmd.Unmarshal(unmarshalBuffer);

            // 测试GetIsEnabled方法
            (void)cmd.GetIsEnabled();

            // 测试GetResult方法
            (void)cmd.GetResult();
        }
    }

    // 测试Unmarshal方法 - nullptr场景
    if (shouldSetNull) {
        (void)cmd.Unmarshal(nullptr);
    }

    // 测试TriggerResponse方法
    std::shared_ptr<MechDataBuffer> responseBuffer = nullptr;
    if (!shouldSetNull && size > 0) {
        responseBuffer = std::make_shared<MechDataBuffer>(1);
        if (responseBuffer != nullptr) {
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            responseBuffer->AppendUint8(result);
        }
    }
    cmd.TriggerResponse(responseBuffer);

    // 测试设置回调
    cmd.SetResponseCallback([]() {
        // 回调函数
    });

    // 再次测试TriggerResponse
    cmd.TriggerResponse(responseBuffer);
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::FuzzRegisterMechTrackingEnableCmd(data, size);
    return 0;
}