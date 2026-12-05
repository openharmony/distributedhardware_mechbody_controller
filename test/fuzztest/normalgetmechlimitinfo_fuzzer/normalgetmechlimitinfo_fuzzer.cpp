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
#include "normalgetmechlimitinfo_fuzzer.h"
#include "mc_normal_get_mech_limit_info_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RSP_SIZE = 25;
constexpr size_t BIT_OFFSET_2 = 2;
constexpr int32_t RESULT_OK = 0;

void FuzzFullWorkflow(FuzzedDataProvider &provider)
{
    NormalGetMechLimitInfoCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        size_t offset = 0;
        if (dataBuffer->Data() != nullptr) {
            uint8_t reserved1 = provider.ConsumeIntegral<uint8_t>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved1, sizeof(reserved1));
            offset += sizeof(reserved1);
            uint8_t reserved2 = provider.ConsumeIntegral<uint8_t>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &reserved2, sizeof(reserved2));
            offset += sizeof(reserved2);
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &result, sizeof(result));
            offset += sizeof(result);
            float yawMax = provider.ConsumeFloatingPoint<float>();
            int32_t retYawMax = memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &yawMax, sizeof(yawMax));
            if (retYawMax != RESULT_OK) {
                return;
            }
            offset += sizeof(yawMax);
            float yawMin = provider.ConsumeFloatingPoint<float>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &yawMin, sizeof(yawMin));
            offset += sizeof(yawMin);
            float rollMax = provider.ConsumeFloatingPoint<float>();
            int32_t ret = memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &rollMax, sizeof(rollMax));
            if (ret != RESULT_OK) {
                return;
            }
            offset += sizeof(rollMax);
            float rollMin = provider.ConsumeFloatingPoint<float>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &rollMin, sizeof(rollMin));
            offset += sizeof(rollMin);
            float pitchMax = provider.ConsumeFloatingPoint<float>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &pitchMax, sizeof(pitchMax));
            offset += sizeof(pitchMax);
            float pitchMin = provider.ConsumeFloatingPoint<float>();
            (void)memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &pitchMin, sizeof(pitchMin));
        }
        cmd.TriggerResponse(dataBuffer);
        const RotateDegreeLimit &params = cmd.GetParams();
        uint8_t result = cmd.GetResult();
        (void)params;
        (void)result;
    }
}
}  // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzFullWorkflow(provider);
    return 0;
}