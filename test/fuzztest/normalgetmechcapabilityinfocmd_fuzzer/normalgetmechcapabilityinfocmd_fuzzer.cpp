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

#include "normalgetmechcapabilityinfocmd_fuzzer.h"
#include "mc_normal_get_mech_capability_info_cmd.h"
#include "mc_data_buffer.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <securec.h>

namespace OHOS {
using namespace OHOS::MechBodyController;
constexpr int32_t RESULT_OK = 0;

std::shared_ptr<MechDataBuffer> FuzzCreateAndInitBuffer(FuzzedDataProvider &provider, size_t dataSize)
{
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
            offset += sizeof(result);
            uint8_t bitResult = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &bitResult, sizeof(bitResult));
            offset += sizeof(bitResult);
            uint8_t placeholder = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &placeholder, sizeof(placeholder));
            offset += sizeof(placeholder);
            uint8_t trackPoints = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &trackPoints, sizeof(trackPoints));
            offset += sizeof(trackPoints);
            uint8_t yawable = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &yawable, sizeof(yawable));
            offset += sizeof(yawable);
            uint8_t rollable = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &rollable, sizeof(rollable));
            offset += sizeof(rollable);
            uint8_t pitchable = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &pitchable, sizeof(pitchable));
            offset += sizeof(pitchable);
            float yawmaxspeed = provider.ConsumeFloatingPoint<float>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &yawmaxspeed, sizeof(yawmaxspeed));
            offset += sizeof(yawmaxspeed);
            float rollmaxspeed = provider.ConsumeFloatingPoint<float>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &rollmaxspeed, sizeof(rollmaxspeed));
            offset += sizeof(rollmaxspeed);
            float pitchmaxspeed = provider.ConsumeFloatingPoint<float>();
            auto ret = memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &pitchmaxspeed, sizeof(pitchmaxspeed));
            if (ret != RESULT_OK) {
                return dataBuffer;
            }
            offset += sizeof(pitchmaxspeed);
            uint16_t maxturntime = provider.ConsumeIntegral<uint16_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &maxturntime, sizeof(maxturntime));
        }
    }
    return dataBuffer;
}

void FuzzTestGetMechCapabilityInfoCmd(FuzzedDataProvider &provider)
{
    NormalGetMechCapabilityInfoCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = 23;
    auto dataBuffer = FuzzCreateAndInitBuffer(provider, dataSize);
    cmd.TriggerResponse(nullptr);
    cmd.TriggerResponse(dataBuffer);
    DeviceCapabilityInfo params = cmd.GetParams();
    uint8_t retResult = cmd.GetResult();
    (void)params;
    (void)retResult;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider fdp(data, size);
    FuzzTestGetMechCapabilityInfoCmd(fdp);
    return 0;
}

} // namespace OHOS