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
#include "normalregistermechgenericeventcmd_fuzzer.h"
#include "mc_normal_register_mech_generic_event_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RPT_SIZE = 3;
constexpr size_t BIT_OFFSET_2 = 2;
constexpr uint8_t CMD_GET_MECH_ATTACH_TYPE = 0x00;
constexpr uint8_t CMD_GET_MECH_AXIS_TYPE = 0x01;
constexpr uint8_t CMD_GET_MECH_POWER_TYPE = 0x02;

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    NormalRegisterMechGenericEventCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data(), dataSize, &result, sizeof(result));
        }
    }
    cmd.TriggerResponse(dataBuffer);
    cmd.TriggerResponse(nullptr);
}

void FuzzUnmarshalAttachEvent(FuzzedDataProvider &provider)
{
    NormalRegisterMechGenericEventCmd cmd;
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t resultType = CMD_GET_MECH_ATTACH_TYPE;
            uint8_t resultLength = 1;
            uint8_t attached = provider.ConsumeIntegral<uint8_t>();
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultType, sizeof(resultType));
            offset += sizeof(resultType);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultLength, sizeof(resultLength));
            offset += sizeof(resultLength);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &attached, sizeof(attached));
        }
    }
    bool unmarshalResult = cmd.Unmarshal(dataBuffer);
    (void)unmarshalResult;
    DeviceStateInfo params = cmd.GetParams();
    uint8_t result = cmd.GetResult();
    uint8_t lowPower = cmd.GetLowPower();
    (void)params;
    (void)result;
    (void)lowPower;
}

void FuzzUnmarshalAxisEvent(FuzzedDataProvider &provider)
{
    NormalRegisterMechGenericEventCmd cmd;
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t resultType = CMD_GET_MECH_AXIS_TYPE;
            uint8_t resultLength = 1;
            uint8_t bitResult = provider.ConsumeIntegral<uint8_t>();
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultType, sizeof(resultType));
            offset += sizeof(resultType);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultLength, sizeof(resultLength));
            offset += sizeof(resultLength);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &bitResult, sizeof(bitResult));
        }
    }
    bool result = cmd.Unmarshal(dataBuffer);
    (void)result;
}

void FuzzUnmarshalPowerEvent(FuzzedDataProvider &provider)
{
    NormalRegisterMechGenericEventCmd cmd;
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t resultType = CMD_GET_MECH_POWER_TYPE;
            uint8_t resultLength = 1;
            uint8_t bitResult = provider.ConsumeIntegral<uint8_t>();
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultType, sizeof(resultType));
            offset += sizeof(resultType);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultLength, sizeof(resultLength));
            offset += sizeof(resultLength);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &bitResult, sizeof(bitResult));
        }
    }
    bool result = cmd.Unmarshal(dataBuffer);
    (void)result;
}

void FuzzUnmarshalUnknownEvent(FuzzedDataProvider &provider)
{
    NormalRegisterMechGenericEventCmd cmd;
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t resultType = 0xFF;
            uint8_t resultLength = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &resultType, sizeof(resultType));
            offset += sizeof(resultType);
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
    FuzzTriggerResponseWithData(provider);
    FuzzUnmarshalAttachEvent(provider);
    FuzzUnmarshalAxisEvent(provider);
    FuzzUnmarshalPowerEvent(provider);
    FuzzUnmarshalUnknownEvent(provider);
    return 0;
}