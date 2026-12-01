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

#include "mcsetmechmotioncontrolcmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <memory>
#include <securec.h>

#include "mc_set_mech_motion_control_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"

namespace OHOS {
namespace MechBodyController {

void SetMechMotionControlCmdWithAllValuesFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    ControlCommand action = static_cast<ControlCommand>(provider.ConsumeIntegralInRange<int32_t>(-1, 2));
    SetMechMotionControlCmd cmd(action);
    auto buffer = cmd.Marshal();
    size_t dataSize = 3;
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
        }
    }
    cmd.TriggerResponse(dataBuffer);
    ControlCommand retrievedAction = cmd.GetAction();
    uint8_t result = cmd.GetResult();
    (void)retrievedAction;
    (void)result;
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::SetMechMotionControlCmdWithAllValuesFuzzTest(data, size);
    return 0;
}