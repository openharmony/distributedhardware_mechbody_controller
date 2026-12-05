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
#include "normalsetmechrotationtracecmd_fuzzer.h"
#include "mc_normal_set_mech_rotation_trace_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>
#include <vector>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RSP_SIZE = 4;
constexpr size_t BIT_OFFSET_2 = 2;
constexpr size_t CMD_MAX_POINT_SIZE = 10;

void FuzzMarshalMethod(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    uint8_t pointNum = provider.ConsumeIntegralInRange<uint8_t>(0, CMD_MAX_POINT_SIZE);

    std::vector<RotateParam> params;
    for (uint8_t i = 0; i < pointNum; i++) {
        RotateParam param;
        param.duration = provider.ConsumeIntegral<uint16_t>();
        param.degree.yaw = provider.ConsumeFloatingPoint<float>();
        param.degree.roll = provider.ConsumeFloatingPoint<float>();
        param.degree.pitch = provider.ConsumeFloatingPoint<float>();
        params.push_back(param);
    }

    NormalSetMechRotationTraceCmd cmd(taskId, params);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzMarshalWithMaxPoints(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();

    std::vector<RotateParam> params;
    for (size_t i = 0; i < CMD_MAX_POINT_SIZE; i++) {
        RotateParam param;
        param.duration = provider.ConsumeIntegral<uint16_t>();
        param.degree.yaw = provider.ConsumeFloatingPoint<float>();
        param.degree.roll = provider.ConsumeFloatingPoint<float>();
        param.degree.pitch = provider.ConsumeFloatingPoint<float>();
        params.push_back(param);
    }

    NormalSetMechRotationTraceCmd cmd(taskId, params);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    std::vector<RotateParam> params;
    NormalSetMechRotationTraceCmd cmd(0, params);

    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            size_t offset = 0;
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &taskId, sizeof(taskId));
            offset += sizeof(taskId);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
        }
    }
    cmd.TriggerResponse(dataBuffer);
}

void FuzzGetters(FuzzedDataProvider &provider)
{
    uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
    uint8_t pointNum = provider.ConsumeIntegralInRange<uint8_t>(0, CMD_MAX_POINT_SIZE);

    std::vector<RotateParam> params;
    for (uint8_t i = 0; i < pointNum; i++) {
        RotateParam param;
        param.duration = provider.ConsumeIntegral<uint16_t>();
        param.degree.yaw = provider.ConsumeFloatingPoint<float>();
        param.degree.roll = provider.ConsumeFloatingPoint<float>();
        param.degree.pitch = provider.ConsumeFloatingPoint<float>();
        params.push_back(param);
    }

    NormalSetMechRotationTraceCmd cmd(taskId, params);
    const std::vector<RotateParam>& resultParams = cmd.GetParams();
    uint8_t result = cmd.GetResult();
    (void)resultParams;
    (void)result;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzMarshalMethod(provider);
    FuzzMarshalWithMaxPoints(provider);
    FuzzTriggerResponseWithData(provider);
    FuzzGetters(provider);
    return 0;
}