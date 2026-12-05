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
#include <securec.h>
#include "normalgetmechbaseinfocmd_fuzzer.h"
#include "mc_normal_get_mech_base_info_cmd.h"
#include "mc_data_buffer.h"

using namespace OHOS;
using namespace OHOS::MechBodyController;

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_50 = 50;

namespace {

constexpr size_t BIT_OFFSET_2 = 2;
constexpr size_t ADDRESS_COUNT = 6;

void FuzzTriggerResponseWithValidData(FuzzedDataProvider &provider)
{
    NormalGetMechBaseInfoCmd cmd;
    auto marshalBuffer = cmd.Marshal();
    size_t nameLength = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_50);
    size_t dataSize = BIT_OFFSET_2 + 3 + ADDRESS_COUNT + nameLength;
    auto dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        size_t offset = 0;
        if (dataBuffer->Data() != nullptr) {
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
            offset += sizeof(result);
            uint8_t devType = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &devType, sizeof(devType));
            offset += sizeof(devType);
            uint8_t ctrlType = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &ctrlType, sizeof(ctrlType));
            offset += sizeof(ctrlType);
            uint8_t protocolVer = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &protocolVer, sizeof(protocolVer));
            offset += sizeof(protocolVer);
            for (size_t i = 0; i < ADDRESS_COUNT; ++i) {
                uint8_t macByte = provider.ConsumeIntegral<uint8_t>();
                memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &macByte, sizeof(macByte));
                offset += sizeof(macByte);
            }
            for (size_t i = 0; i < nameLength; ++i) {
                uint8_t nameByte = provider.ConsumeIntegral<uint8_t>();
                memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &nameByte, sizeof(nameByte));
                offset += sizeof(nameByte);
            }
        }
    }
    cmd.TriggerResponse(nullptr);
    cmd.TriggerResponse(dataBuffer);
    DeviceBaseInfo params = cmd.GetParams();
    uint8_t result = cmd.GetResult();
    (void)params;
    (void)result;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzTriggerResponseWithValidData(provider);
    return 0;
}