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
#include "normalsetmechrotationtolocationcmd_fuzzer.h"
#include "mc_normal_set_mech_rotation_to_location_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RSP_SIZE = 4;
constexpr size_t BIT_OFFSET_2 = 2;

void FuzzMarshalMethod(FuzzedDataProvider &provider)
{
    RotateToLocationParam params;
    params.taskId = provider.ConsumeIntegral<uint16_t>();
    params.rotateMap = provider.ConsumeIntegral<uint8_t>();
    params.rotateTime = provider.ConsumeIntegral<uint16_t>();
    params.yawRadian = provider.ConsumeFloatingPoint<float>();
    params.rollRadian = provider.ConsumeFloatingPoint<float>();
    params.pitchRadian = provider.ConsumeFloatingPoint<float>();

    NormalSetMechRotationToLocationCmd cmd(params);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    RotateToLocationParam params;
    NormalSetMechRotationToLocationCmd cmd(params);

    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            uint8_t limitInfo = provider.ConsumeIntegral<uint8_t>();
            size_t offset = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &taskId, sizeof(taskId));
            offset += sizeof(taskId);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
            offset += sizeof(result);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &limitInfo, sizeof(limitInfo));
        }
    }
    cmd.TriggerResponse(dataBuffer);
}

void FuzzTriggerResponseWithLimitInfo(FuzzedDataProvider &provider)
{
    RotateToLocationParam params;
    NormalSetMechRotationToLocationCmd cmd(params);

    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            uint8_t limitInfo = provider.ConsumeIntegral<uint8_t>();
            size_t offset = 0;
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &taskId, sizeof(taskId));
            offset += sizeof(taskId);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
            offset += sizeof(result);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &limitInfo, sizeof(limitInfo));
        }
    }
    cmd.TriggerResponse(dataBuffer);
}

void FuzzGetters(FuzzedDataProvider &provider)
{
    RotateToLocationParam params;
    params.taskId = provider.ConsumeIntegral<uint16_t>();
    params.rotateMap = provider.ConsumeIntegral<uint8_t>();
    params.rotateTime = provider.ConsumeIntegral<uint16_t>();
    params.yawRadian = provider.ConsumeFloatingPoint<float>();
    params.rollRadian = provider.ConsumeFloatingPoint<float>();
    params.pitchRadian = provider.ConsumeFloatingPoint<float>();

    NormalSetMechRotationToLocationCmd cmd(params);
    const RotateToLocationParam& resultParams = cmd.GetParams();
    const RotationAxesStatus& status = cmd.GetRotationAxesStatus();
    uint8_t result = cmd.GetResult();
    (void)resultParams;
    (void)status;
    (void)result;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzMarshalMethod(provider);
    FuzzTriggerResponseWithData(provider);
    FuzzTriggerResponseWithLimitInfo(provider);
    FuzzGetters(provider);
    return 0;
}