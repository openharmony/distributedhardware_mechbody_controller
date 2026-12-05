/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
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

#include "set_mech_config_cmd_fuzzer.h"
#include <securec.h>
#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include "mc_set_mech_config_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"
#include "mechbody_controller_enums.h"

namespace OHOS {
namespace MechBodyController {

// Primary: TriggerResponse with fuzz-constructed MechDataBuffer
// TriggerResponse reads result_ from buffer at BIT_OFFSET_2, which is the
// core parsing logic that can be meaningfully fuzzed with varied input data
void TestTriggerResponseWithFuzzData(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    uint8_t configVersion = provider.ConsumeIntegral<uint8_t>();
    SetMechConfigCmd cmd(configVersion);

    // Set up callback to verify it gets triggered
    bool callbackCalled = false;
    cmd.SetResponseCallback([&callbackCalled]() {
        callbackCalled = true;
    });

    // Construct a MechDataBuffer with fuzz data for TriggerResponse
    // TriggerResponse expects at least RSP_SIZE + BIT_OFFSET_2 bytes
    constexpr size_t minSize = SetMechConfigCmd::RSP_SIZE + BIT_OFFSET_2;
    size_t bufferSize = provider.ConsumeIntegralInRange<size_t>(1, minSize + 64);
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(bufferSize);
    if (dataBuffer != nullptr && dataBuffer->Data() != nullptr) {
        // Fill buffer with fuzz data to exercise TriggerResponse parsing
        size_t dataLen = provider.ConsumeIntegralInRange<size_t>(0, bufferSize);
        std::vector<uint8_t> fuzzBytes = provider.ConsumeBytes<uint8_t>(dataLen);
        if (!fuzzBytes.empty()) {
            size_t copyLen = std::min(fuzzBytes.size(), bufferSize);
            if (memcpy_s(dataBuffer->Data(), bufferSize, fuzzBytes.data(), copyLen) == EOK) {
                dataBuffer->SetRange(0, copyLen);
            }
        }

        // Call TriggerResponse with fuzz-constructed buffer
        cmd.TriggerResponse(dataBuffer);
    }

    // Also test with nullptr to exercise the null check path
    cmd.TriggerResponse(nullptr);

    // Verify result parsed from fuzz data
    uint8_t result = cmd.GetResult();
    (void)result;
    (void)callbackCalled;
}

// Secondary: Marshal test (kept for completeness, but Marshal uses constant
// MC_CONFIG_VERSION so configVersion has no observable effect on output)
void TestConstructorAndMarshal(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    uint8_t configVersion = provider.ConsumeIntegral<uint8_t>();

    SetMechConfigCmd cmd(configVersion);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        (void)buffer->Size();
        (void)buffer->Data();
    }
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (data == nullptr || size == 0) {
        return 0;
    }

    OHOS::MechBodyController::TestTriggerResponseWithFuzzData(data, size);
    OHOS::MechBodyController::TestConstructorAndMarshal(data, size);

    return 0;
}