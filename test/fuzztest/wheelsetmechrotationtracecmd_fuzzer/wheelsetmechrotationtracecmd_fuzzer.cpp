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
#include "wheelsetmechrotationtracecmd_fuzzer.h"
#include "mc_wheel_set_mech_rotation_trace_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_5 = 5;
static constexpr uint32_t FUZZ_VAL_20 = 20;

namespace {

constexpr size_t BIT_OFFSET_2 = 2;
constexpr size_t RSP_SIZE = 3;
constexpr size_t CMD_MAX_POINT_SIZE = 16;

void FuzzConstructor(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    size_t pointNum = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_20);
    std::vector<RotateParam> params;
    for (size_t i = 0; i < pointNum; i++) {
        RotateParam param;
        param.duration = provider.ConsumeIntegral<int32_t>();
        param.forwardSpeed = provider.ConsumeIntegral<int16_t>();
        param.turningSpeed = provider.ConsumeFloatingPoint<float>();
        params.push_back(param);
    }
    WheelSetMechRotationTraceCmd cmd(taskId, params);
}

void FuzzMarshal(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    size_t pointNum = provider.ConsumeIntegralInRange<size_t>(0, CMD_MAX_POINT_SIZE);
    std::vector<RotateParam> params;
    for (size_t i = 0; i < pointNum; i++) {
        RotateParam param;
        param.duration = provider.ConsumeIntegral<int32_t>();
        param.forwardSpeed = provider.ConsumeIntegral<int16_t>();
        param.turningSpeed = provider.ConsumeFloatingPoint<float>();
        params.push_back(param);
    }
    WheelSetMechRotationTraceCmd cmd(taskId, params);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    size_t pointNum = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_5);
    std::vector<RotateParam> params;
    for (size_t i = 0; i < pointNum; i++) {
        RotateParam param;
        param.duration = provider.ConsumeIntegral<int32_t>();
        param.forwardSpeed = provider.ConsumeIntegral<int16_t>();
        param.turningSpeed = provider.ConsumeFloatingPoint<float>();
        params.push_back(param);
    }
    WheelSetMechRotationTraceCmd cmd(taskId, params);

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
            uint16_t responseTaskId = provider.ConsumeIntegral<uint16_t>();
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &responseTaskId, sizeof(responseTaskId));
            offset += sizeof(responseTaskId);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
        }
    }
    cmd.TriggerResponse(dataBuffer);
    uint8_t result = cmd.GetResult();
    (void)result;
}

void FuzzTriggerResponseWithNull(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    std::vector<RotateParam> params;
    WheelSetMechRotationTraceCmd cmd(taskId, params);
    cmd.TriggerResponse(nullptr);
}

void FuzzTriggerResponseWithSmallBuffer(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    std::vector<RotateParam> params;
    WheelSetMechRotationTraceCmd cmd(taskId, params);

    size_t dataSize = provider.ConsumeIntegralInRange<size_t>(0, RSP_SIZE + BIT_OFFSET_2 - 1);
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
    }
    cmd.TriggerResponse(dataBuffer);
}

void FuzzGetParams(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    size_t pointNum = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_5);
    std::vector<RotateParam> params;
    for (size_t i = 0; i < pointNum; i++) {
        RotateParam param;
        param.duration = provider.ConsumeIntegral<int32_t>();
        param.forwardSpeed = provider.ConsumeIntegral<int16_t>();
        param.turningSpeed = provider.ConsumeFloatingPoint<float>();
        params.push_back(param);
    }
    WheelSetMechRotationTraceCmd cmd(taskId, params);
    const std::vector<RotateParam>& resultParams = cmd.GetParams();
    (void)resultParams;
}

void FuzzGetResult(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    std::vector<RotateParam> params;
    WheelSetMechRotationTraceCmd cmd(taskId, params);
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
    FuzzGetParams(provider);
    FuzzGetResult(provider);
    return 0;
}