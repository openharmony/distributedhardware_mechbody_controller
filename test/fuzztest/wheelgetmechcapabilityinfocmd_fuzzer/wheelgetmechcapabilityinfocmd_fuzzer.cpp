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
#include "wheelgetmechcapabilityinfocmd_fuzzer.h"
#include "mc_wheel_get_mech_capability_info_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RSP_SIZE = 20;
constexpr size_t BIT_OFFSET_2 = 2;
constexpr int32_t RESULT_OK = 0;

void FillDataBuffer(FuzzedDataProvider &provider, std::shared_ptr<MechDataBuffer> dataBuffer, size_t dataSize)
{
    size_t offset = 0;
    uint8_t result = provider.ConsumeIntegral<uint8_t>();
    uint8_t bitResult = provider.ConsumeIntegral<uint8_t>();
    uint8_t placeholder = provider.ConsumeIntegral<uint8_t>();
    uint8_t sequenceCount = provider.ConsumeIntegral<uint8_t>();
    uint8_t directionSupport = provider.ConsumeIntegral<uint8_t>();
    uint8_t reservedFlags5 = provider.ConsumeIntegral<uint8_t>();
    int16_t maxForwardSpeed = provider.ConsumeIntegral<int16_t>();
    int16_t maxBackwardSpeed = provider.ConsumeIntegral<int16_t>();
    int16_t maxLateralSpeed = provider.ConsumeIntegral<int16_t>();
    int16_t maxLinearSpeed = provider.ConsumeIntegral<int16_t>();
    float maxRotationSpeed = provider.ConsumeFloatingPoint<float>();
    uint16_t maxWheelCtrlTime = provider.ConsumeIntegral<uint16_t>();
    uint8_t reserved = 0;
    memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
    offset += sizeof(reserved);
    memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
    offset += sizeof(reserved);
    memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
    offset += sizeof(result);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &bitResult, sizeof(bitResult));
    offset += sizeof(bitResult);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &placeholder, sizeof(placeholder));
    offset += sizeof(placeholder);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &sequenceCount, sizeof(sequenceCount));
    offset += sizeof(sequenceCount);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &directionSupport, sizeof(directionSupport));
    offset += sizeof(directionSupport);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reservedFlags5, sizeof(reservedFlags5));
    offset += sizeof(reservedFlags5);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &maxForwardSpeed, sizeof(maxForwardSpeed));
    offset += sizeof(maxForwardSpeed);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &maxBackwardSpeed, sizeof(maxBackwardSpeed));
    offset += sizeof(maxBackwardSpeed);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &maxLateralSpeed, sizeof(maxLateralSpeed));
    offset += sizeof(maxLateralSpeed);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &maxLinearSpeed, sizeof(maxLinearSpeed));
    offset += sizeof(maxLinearSpeed);
    int32_t ret = memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &maxRotationSpeed, sizeof(maxRotationSpeed));
    if (ret != RESULT_OK) {
        return;
    }
    offset += sizeof(maxRotationSpeed);
    (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &maxWheelCtrlTime, sizeof(maxWheelCtrlTime));
}

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    WheelGetMechCapabilityInfoCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            FillDataBuffer(provider, dataBuffer, dataSize);
        }
    }
    cmd.TriggerResponse(dataBuffer);
    WheelCapabilityInfo params = cmd.GetParams();
    uint8_t result = cmd.GetResult();
    (void)params;
    (void)result;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzTriggerResponseWithData(provider);
    return 0;
}