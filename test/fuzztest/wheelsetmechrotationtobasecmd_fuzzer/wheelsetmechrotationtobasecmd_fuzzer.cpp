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
#include <cfloat>
#include "wheelsetmechrotationtobasecmd_fuzzer.h"
#include "mc_wheel_set_mech_rotation_to_base_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t BIT_OFFSET_2 = 2;
constexpr size_t RSP_SIZE = 3;

void FuzzConstructor(FuzzedDataProvider &provider)
{
    RotateToBaseParam params{
        provider.ConsumeIntegral<uint16_t>(),  // taskId
        provider.ConsumeIntegral<uint16_t>(),  // rotateTime
        provider.ConsumeIntegral<int16_t>(),   // forwardSpeed
        provider.ConsumeFloatingPoint<float>() // turningSpeed
    };
    WheelSetMechRotationToBaseCmd cmd(params);
}

void FuzzMarshal(FuzzedDataProvider &provider)
{
    RotateToBaseParam params{
        provider.ConsumeIntegral<uint16_t>(),  // taskId
        provider.ConsumeIntegral<uint16_t>(),  // rotateTime
        provider.ConsumeIntegral<int16_t>(),   // forwardSpeed
        provider.ConsumeFloatingPoint<float>() // turningSpeed
    };
    WheelSetMechRotationToBaseCmd cmd(params);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    RotateToBaseParam params{
        provider.ConsumeIntegral<uint16_t>(),  // taskId
        provider.ConsumeIntegral<uint16_t>(),  // rotateTime
        provider.ConsumeIntegral<int16_t>(),   // forwardSpeed
        provider.ConsumeFloatingPoint<float>() // turningSpeed
    };
    WheelSetMechRotationToBaseCmd cmd(params);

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
            uint16_t taskId = provider.ConsumeIntegral<uint16_t>();
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &taskId, sizeof(taskId));
            offset += sizeof(taskId);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
        }
    }
    cmd.TriggerResponse(dataBuffer);
    uint8_t result = cmd.GetResult();
    (void)result;
}

void FuzzTriggerResponseWithNull(FuzzedDataProvider &provider)
{
    RotateToBaseParam params{
        provider.ConsumeIntegral<uint16_t>(),  // taskId
        provider.ConsumeIntegral<uint16_t>(),  // rotateTime
        provider.ConsumeIntegral<int16_t>(),   // forwardSpeed
        provider.ConsumeFloatingPoint<float>() // turningSpeed
    };
    WheelSetMechRotationToBaseCmd cmd(params);
    cmd.TriggerResponse(nullptr);
}

void FuzzTriggerResponseWithSmallBuffer(FuzzedDataProvider &provider)
{
    RotateToBaseParam params{
        provider.ConsumeIntegral<uint16_t>(),  // taskId
        provider.ConsumeIntegral<uint16_t>(),  // rotateTime
        provider.ConsumeIntegral<int16_t>(),   // forwardSpeed
        provider.ConsumeFloatingPoint<float>() // turningSpeed
    };
    WheelSetMechRotationToBaseCmd cmd(params);

    size_t dataSize = provider.ConsumeIntegralInRange<size_t>(0, RSP_SIZE + BIT_OFFSET_2 - 1);
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
    }
    cmd.TriggerResponse(dataBuffer);
}

void FuzzGetParams(FuzzedDataProvider &provider)
{
    RotateToBaseParam params{
        provider.ConsumeIntegral<uint16_t>(),  // taskId
        provider.ConsumeIntegral<uint16_t>(),  // rotateTime
        provider.ConsumeIntegral<int16_t>(),   // forwardSpeed
        provider.ConsumeFloatingPoint<float>() // turningSpeed
    };
    WheelSetMechRotationToBaseCmd cmd(params);
    const RotateToBaseParam& result = cmd.GetParams();
    (void)result;
}

void FuzzGetResult(FuzzedDataProvider &provider)
{
    RotateToBaseParam params{
        provider.ConsumeIntegral<uint16_t>(),  // taskId
        provider.ConsumeIntegral<uint16_t>(),  // rotateTime
        provider.ConsumeIntegral<int16_t>(),   // forwardSpeed
        provider.ConsumeFloatingPoint<float>() // turningSpeed
    };
    WheelSetMechRotationToBaseCmd cmd(params);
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