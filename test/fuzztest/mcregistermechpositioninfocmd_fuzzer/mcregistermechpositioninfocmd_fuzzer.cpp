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

#include "mcregistermechpositioninfocmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <memory>
#include <securec.h>

#include "mc_register_mech_position_info_cmd.h"
#include "mc_data_buffer.h"

namespace OHOS {
namespace MechBodyController {
void RegisterMechPositionInfoCmdWithAllValuesFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    RegisterMechPositionInfoCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = 14; // RPT_SIZE + BIT_OFFSET_2 = 12 + 2
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);

        // Test with different position values
        float pitch = provider.ConsumeFloatingPoint<float>();
        float roll = provider.ConsumeFloatingPoint<float>();
        float yaw = provider.ConsumeFloatingPoint<float>();
        size_t offset = 0;
        if (dataBuffer->Data() != nullptr) {
            uint8_t reserved = 0;
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved, sizeof(reserved));
            offset += sizeof(reserved);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &pitch, sizeof(pitch));
            offset += sizeof(pitch);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &roll, sizeof(roll));
            offset += sizeof(roll);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &yaw, sizeof(yaw));
        }
    }

    cmd.TriggerResponse(dataBuffer);
    bool result = cmd.Unmarshal(dataBuffer);
    const EulerAngles& position = cmd.GetPosition();

    (void)result;
    (void)position;
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::RegisterMechPositionInfoCmdWithAllValuesFuzzTest(data, size);
    return 0;
}