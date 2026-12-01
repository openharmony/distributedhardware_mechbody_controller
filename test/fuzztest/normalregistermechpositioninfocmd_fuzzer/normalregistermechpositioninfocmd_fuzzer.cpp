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
#include "normalregistermechpositioninfocmd_fuzzer.h"
#include "mc_normal_register_mech_position_info_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RPT_SIZE = 13;
constexpr size_t BIT_OFFSET_2 = 2;

void FuzzTriggerResponseAndUnmarshal(FuzzedDataProvider &provider)
{
    NormalRegisterMechPositionInfoCmd cmd;
    cmd.Marshal();
    size_t dataSize = RPT_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            size_t offset = 0;
            uint8_t limitStatus = provider.ConsumeIntegral<uint8_t>();
            float yaw = provider.ConsumeFloatingPoint<float>();
            float roll = provider.ConsumeFloatingPoint<float>();
            float pitch = provider.ConsumeFloatingPoint<float>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &limitStatus, sizeof(limitStatus));
            offset += sizeof(limitStatus);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &yaw, sizeof(yaw));
            offset += sizeof(yaw);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &roll, sizeof(roll));
            offset += sizeof(roll);
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &pitch, sizeof(pitch));
        }
    }
    cmd.TriggerResponse(dataBuffer);
    const EulerAngles& position = cmd.GetPosition();
    uint8_t result = cmd.GetResult();
    (void)position;
    (void)result;
    bool unmarshalResult = cmd.Unmarshal(dataBuffer);
    (void)unmarshalResult;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzTriggerResponseAndUnmarshal(provider);
    return 0;
}