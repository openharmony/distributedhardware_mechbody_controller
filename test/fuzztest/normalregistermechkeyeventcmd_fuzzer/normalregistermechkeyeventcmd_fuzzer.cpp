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
#include "normalregistermechkeyeventcmd_fuzzer.h"
#include "mc_normal_register_mech_key_event_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_1 = 1;
static constexpr uint32_t FUZZ_VAL_3 = 3;

namespace {

constexpr size_t RPT_SIZE = 3;
constexpr size_t BIT_OFFSET_2 = 2;
constexpr uint8_t CMD_KEY_WHEEL_CLICK = 0x07;
constexpr uint8_t CMD_KEY_STICK_CLICK = 0x08;
constexpr uint8_t SWITCH_MODE = 1;
constexpr uint8_t START_FILMING = 6;

void FuzzUnmarshalKeyEventOneClick(FuzzedDataProvider &provider)
{
    NormalRegisterMechKeyEventCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t keyType = provider.ConsumeIntegralInRange<uint8_t>(SWITCH_MODE, START_FILMING);
            uint8_t resultLength = 1;
            uint8_t buttonFrequency = provider.ConsumeIntegralInRange<uint8_t>(FUZZ_VAL_1, FUZZ_VAL_3);
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &keyType, sizeof(keyType));
            offset += sizeof(keyType);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultLength, sizeof(resultLength));
            offset += sizeof(resultLength);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &buttonFrequency, sizeof(buttonFrequency));
        }
    }
    cmd.TriggerResponse(nullptr);
    cmd.TriggerResponse(dataBuffer);
    bool unmarshalResult = cmd.Unmarshal(dataBuffer);
    (void)unmarshalResult;
    CameraKeyEvent event = cmd.GetEvent();
    uint8_t result = cmd.GetResult();
    int16_t stickX = cmd.GetStickX();
    int16_t stickY = cmd.GetStickY();
    (void)event;
    (void)result;
    (void)stickX;
    (void)stickY;
}

void FuzzUnmarshalWheelEvent(FuzzedDataProvider &provider)
{
    NormalRegisterMechKeyEventCmd cmd;
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2 + 5;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t keyType = CMD_KEY_WHEEL_CLICK;
            uint8_t resultLength = 5;
            int16_t degree = provider.ConsumeIntegral<int16_t>();
            int16_t speed = provider.ConsumeIntegral<int16_t>();
            uint8_t speedRatio = provider.ConsumeIntegral<uint8_t>();
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &keyType, sizeof(keyType));
            offset += sizeof(keyType);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultLength, sizeof(resultLength));
            offset += sizeof(resultLength);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &degree, sizeof(degree));
            offset += sizeof(degree);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &speed, sizeof(speed));
            offset += sizeof(speed);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &speedRatio, sizeof(speedRatio));
        }
    }
    bool result = cmd.Unmarshal(dataBuffer);
    (void)result;
}

void FuzzUnmarshalStickEvent(FuzzedDataProvider &provider)
{
    NormalRegisterMechKeyEventCmd cmd;
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2 + 4;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t keyType = CMD_KEY_STICK_CLICK;
            uint8_t resultLength = 4;
            int16_t stickX = provider.ConsumeIntegral<int16_t>();
            int16_t stickY = provider.ConsumeIntegral<int16_t>();
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &keyType, sizeof(keyType));
            offset += sizeof(keyType);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultLength, sizeof(resultLength));
            offset += sizeof(resultLength);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &stickX, sizeof(stickX));
            offset += sizeof(stickX);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &stickY, sizeof(stickY));
        }
    }
    bool result = cmd.Unmarshal(dataBuffer);
    (void)result;
}

void FuzzUnmarshalUnknownEvent(FuzzedDataProvider &provider)
{
    NormalRegisterMechKeyEventCmd cmd;
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t keyType = provider.ConsumeIntegral<uint8_t>();
            uint8_t resultLength = 1;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &keyType, sizeof(keyType));
            offset += sizeof(keyType);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultLength, sizeof(resultLength));
        }
    }
    bool result = cmd.Unmarshal(dataBuffer);
    (void)result;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzUnmarshalKeyEventOneClick(provider);
    FuzzUnmarshalWheelEvent(provider);
    FuzzUnmarshalStickEvent(provider);
    FuzzUnmarshalUnknownEvent(provider);
    return 0;
}