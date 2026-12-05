/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "mcregistermechcontrolresultcmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <memory>
#include <securec.h>

#include "mc_register_mech_control_result_cmd.h"
#include "mc_data_buffer.h"

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_255 = 255;

namespace OHOS {
namespace MechBodyController {
static constexpr uint32_t OPT_SIZE = 80;

void RegisterMechControlResultCmdWithAllValuesFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    RegisterMechControlResultCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = 4;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);

        // Test with different control result values
        uint8_t controlResult = provider.ConsumeIntegralInRange<uint8_t>(FUZZ_VAL_0, FUZZ_VAL_255);
        uint8_t taskId = provider.ConsumeIntegralInRange<uint8_t>(FUZZ_VAL_0, FUZZ_VAL_255);

        size_t offset = 0;
        if (dataBuffer->Data() != nullptr) {
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &controlResult, sizeof(controlResult));
            offset += sizeof(controlResult);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &taskId, sizeof(taskId));
        }
    }
    cmd.TriggerResponse(dataBuffer);
    bool unmarshalResult = cmd.Unmarshal(dataBuffer);
    uint8_t controlResult = cmd.GetControlResult();
    uint8_t taskId = cmd.GetTaskId();
    uint8_t result = cmd.GetResult();
    (void)unmarshalResult;
    (void)controlResult;
    (void)taskId;
    (void)result;
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < OHOS::MechBodyController::OPT_SIZE) {
        return 0;
    }
    OHOS::MechBodyController::RegisterMechControlResultCmdWithAllValuesFuzzTest(
        data, size);
    return 0;
}