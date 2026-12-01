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

#include <fuzzer/FuzzedDataProvider.h>
#include "wheelsetmechmotioncontrolcmd_fuzzer.h"
#include "mc_wheel_set_mech_motion_control_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t BIT_OFFSET_2 = 2;
constexpr size_t RSP_SIZE = 1;

void FuzzConstructor(FuzzedDataProvider &provider)
{
    int32_t actionValue = provider.ConsumeIntegralInRange<int32_t>(-1, 2);
    ControlCommand action = static_cast<ControlCommand>(actionValue);
    WheelSetMechMotionControlCmd cmd(action);
}

void FuzzMarshal(FuzzedDataProvider &provider)
{
    int32_t actionValue = provider.ConsumeIntegralInRange<int32_t>(-1, 2);
    ControlCommand action = static_cast<ControlCommand>(actionValue);
    WheelSetMechMotionControlCmd cmd(action);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    int32_t actionValue = provider.ConsumeIntegralInRange<int32_t>(-1, 2);
    ControlCommand action = static_cast<ControlCommand>(actionValue);
    WheelSetMechMotionControlCmd cmd(action);

    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
    auto buffer = cmd.Marshal();
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
        }
    }
    cmd.TriggerResponse(dataBuffer);
    uint8_t result = cmd.GetResult();
    (void)result;
}

void FuzzTriggerResponseWithNull(FuzzedDataProvider &provider)
{
    int32_t actionValue = provider.ConsumeIntegralInRange<int32_t>(-1, 2);
    ControlCommand action = static_cast<ControlCommand>(actionValue);
    WheelSetMechMotionControlCmd cmd(action);
    cmd.TriggerResponse(nullptr);
}

void FuzzTriggerResponseWithSmallBuffer(FuzzedDataProvider &provider)
{
    int32_t actionValue = provider.ConsumeIntegralInRange<int32_t>(-1, 2);
    ControlCommand action = static_cast<ControlCommand>(actionValue);
    WheelSetMechMotionControlCmd cmd(action);

    size_t dataSize = provider.ConsumeIntegralInRange<size_t>(0, RSP_SIZE + BIT_OFFSET_2 - 1);
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
    }
    cmd.TriggerResponse(dataBuffer);
}

void FuzzGetAction(FuzzedDataProvider &provider)
{
    int32_t actionValue = provider.ConsumeIntegralInRange<int32_t>(-1, 2);
    ControlCommand action = static_cast<ControlCommand>(actionValue);
    WheelSetMechMotionControlCmd cmd(action);
    ControlCommand result = cmd.GetAction();
    (void)result;
}

void FuzzGetResult(FuzzedDataProvider &provider)
{
    int32_t actionValue = provider.ConsumeIntegralInRange<int32_t>(-1, 2);
    ControlCommand action = static_cast<ControlCommand>(actionValue);
    WheelSetMechMotionControlCmd cmd(action);
    uint8_t result = cmd.GetResult();
    (void)result;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzConstructor(provider);
    FuzzMarshal(provider);
    FuzzTriggerResponseWithData(provider);
    FuzzTriggerResponseWithNull(provider);
    FuzzTriggerResponseWithSmallBuffer(provider);
    FuzzGetAction(provider);
    FuzzGetResult(provider);
    return 0;
}