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
#include "normalregistermechtrackingenablecmd_fuzzer.h"
#include "mc_normal_register_mech_tracking_enable_cmd.h"
#include "mc_data_buffer.h"

using namespace OHOS;
using namespace OHOS::MechBodyController;

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_10 = 10;
static constexpr uint32_t FUZZ_VAL_12 = 12;

namespace {

enum class TestFunctionId {
    FUZZ_CONSTRUCTOR = 0,
    FUZZ_MARSHAL = 1,
    FUZZ_UNMARSHAL_WITH_NULL = 2,
    FUZZ_UNMARSHAL_WITH_SMALL_BUFFER = 3,
    FUZZ_UNMARSHAL_WITH_ENABLED = 4,
    FUZZ_UNMARSHAL_WITH_DISABLED = 5,
    FUZZ_UNMARSHAL_WITH_RANDOM_VALUE = 6,
    FUZZ_TRIGGER_RESPONSE_WITH_NULL = 7,
    FUZZ_TRIGGER_RESPONSE_WITH_SMALL_BUFFER = 8,
    FUZZ_TRIGGER_RESPONSE_WITH_VALID_DATA = 9,
    FUZZ_GET_IS_ENABLED = 10,
    FUZZ_GET_RESULT = 11,
    FUZZ_FULL_WORKFLOW = 12
};

void FuzzConstructor(FuzzedDataProvider &provider)
{
    if (provider.ConsumeBool()) {
        NormalRegisterMechTrackingEnableCmd cmd;
    }
}

void FuzzMarshal(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;
    if (provider.ConsumeBool()) {
        auto buffer = cmd.Marshal();
    }
}

void FuzzUnmarshalWithNull(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;
    if (provider.ConsumeBool()) {
        bool result = cmd.Unmarshal(nullptr);
        (void)result;
    }
}

void FuzzUnmarshalWithSmallBuffer(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;
    size_t bufferSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_10);
    auto buffer = std::make_shared<MechDataBuffer>(bufferSize);
    if (buffer != nullptr) {
        bool result = cmd.Unmarshal(buffer);
        (void)result;
    }
}

void FuzzUnmarshalWithEnabled(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;

    auto buffer = std::make_shared<MechDataBuffer>(20);
    if (buffer == nullptr) {
        return;
    }

    buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
    buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
    buffer->AppendUint8(0x01);

    bool result = cmd.Unmarshal(buffer);
    if (provider.ConsumeBool()) {
        (void)result;
    }
}

void FuzzUnmarshalWithDisabled(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;

    auto buffer = std::make_shared<MechDataBuffer>(20);
    if (buffer == nullptr) {
        return;
    }

    buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
    buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
    buffer->AppendUint8(0x00);

    bool result = cmd.Unmarshal(buffer);
    if (provider.ConsumeBool()) {
        (void)result;
    }
}

void FuzzUnmarshalWithRandomValue(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;

    auto buffer = std::make_shared<MechDataBuffer>(20);
    if (buffer == nullptr) {
        return;
    }

    buffer->AppendUint8(0x02);
    buffer->AppendUint8(0x45);
    buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());

    bool result = cmd.Unmarshal(buffer);
    (void)result;
}

void FuzzTriggerResponseWithNull(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;
    if (provider.ConsumeBool()) {
        cmd.TriggerResponse(nullptr);
    }
}

void FuzzTriggerResponseWithSmallBuffer(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;
    size_t bufferSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_10);
    auto buffer = std::make_shared<MechDataBuffer>(bufferSize);
    if (buffer != nullptr) {
        cmd.TriggerResponse(buffer);
    }
}

void FuzzTriggerResponseWithValidData(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;

    auto buffer = std::make_shared<MechDataBuffer>(20);
    if (buffer == nullptr) {
        return;
    }

    buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());

    cmd.TriggerResponse(buffer);
}

void FuzzGetIsEnabled(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;
    if (provider.ConsumeBool()) {
        bool isEnabled = cmd.GetIsEnabled();
        (void)isEnabled;
    }
}

void FuzzGetResult(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;
    if (provider.ConsumeBool()) {
        uint8_t result = cmd.GetResult();
        (void)result;
    }
}

void FuzzFullWorkflow(FuzzedDataProvider &provider)
{
    NormalRegisterMechTrackingEnableCmd cmd;

    auto marshalBuffer = cmd.Marshal();

    bool shouldTestNull = provider.ConsumeBool();
    if (shouldTestNull) {
        cmd.Unmarshal(nullptr);
        cmd.TriggerResponse(nullptr);
    } else {
        auto buffer = std::make_shared<MechDataBuffer>(20);
        if (buffer != nullptr) {
            buffer->AppendUint8(0x02);
            buffer->AppendUint8(0x45);
            buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());

            bool result = cmd.Unmarshal(buffer);
            (void)result;

            bool isEnabled = cmd.GetIsEnabled();
            uint8_t resultValue = cmd.GetResult();
            (void)isEnabled;
            (void)resultValue;

            auto responseBuffer = std::make_shared<MechDataBuffer>(20);
            if (responseBuffer != nullptr) {
                responseBuffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
                cmd.TriggerResponse(responseBuffer);
            }
        }
    }
}

void RunFuzzTest(FuzzedDataProvider &provider)
{
    int32_t testFunctionId = provider.ConsumeIntegralInRange<int32_t>(FUZZ_VAL_0, FUZZ_VAL_12);

    switch (static_cast<TestFunctionId>(testFunctionId)) {
        case TestFunctionId::FUZZ_CONSTRUCTOR:
            FuzzConstructor(provider);
            break;
        case TestFunctionId::FUZZ_MARSHAL:
            FuzzMarshal(provider);
            break;
        case TestFunctionId::FUZZ_UNMARSHAL_WITH_NULL:
            FuzzUnmarshalWithNull(provider);
            break;
        case TestFunctionId::FUZZ_UNMARSHAL_WITH_SMALL_BUFFER:
            FuzzUnmarshalWithSmallBuffer(provider);
            break;
        case TestFunctionId::FUZZ_UNMARSHAL_WITH_ENABLED:
            FuzzUnmarshalWithEnabled(provider);
            break;
        case TestFunctionId::FUZZ_UNMARSHAL_WITH_DISABLED:
            FuzzUnmarshalWithDisabled(provider);
            break;
        case TestFunctionId::FUZZ_UNMARSHAL_WITH_RANDOM_VALUE:
            FuzzUnmarshalWithRandomValue(provider);
            break;
        case TestFunctionId::FUZZ_TRIGGER_RESPONSE_WITH_NULL:
            FuzzTriggerResponseWithNull(provider);
            break;
        case TestFunctionId::FUZZ_TRIGGER_RESPONSE_WITH_SMALL_BUFFER:
            FuzzTriggerResponseWithSmallBuffer(provider);
            break;
        case TestFunctionId::FUZZ_TRIGGER_RESPONSE_WITH_VALID_DATA:
            FuzzTriggerResponseWithValidData(provider);
            break;
        case TestFunctionId::FUZZ_GET_IS_ENABLED:
            FuzzGetIsEnabled(provider);
            break;
        case TestFunctionId::FUZZ_GET_RESULT:
            FuzzGetResult(provider);
            break;
        case TestFunctionId::FUZZ_FULL_WORKFLOW:
            FuzzFullWorkflow(provider);
            break;
        default:
            break;
    }
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    RunFuzzTest(provider);
    return 0;
}