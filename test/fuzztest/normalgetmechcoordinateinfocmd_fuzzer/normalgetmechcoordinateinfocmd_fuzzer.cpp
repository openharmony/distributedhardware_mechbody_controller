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
#include <securec.h>
#include "normalgetmechcoordinateinfocmd_fuzzer.h"
#include "mc_normal_get_mech_coordinate_info_cmd.h"
#include "mc_data_buffer.h"

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RSP_SIZE = 14;
constexpr size_t BIT_OFFSET_2 = 2;
constexpr int32_t RESULT_OK = 0;

void FuzzFullWorkflow(FuzzedDataProvider &provider)
{
    NormalGetMechCoordinateInfoCmd cmd;
    auto buffer = cmd.Marshal();
    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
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
            float yawPose = provider.ConsumeFloatingPoint<float>();
            int32_t ret = memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &yawPose, sizeof(yawPose));
            if (ret != RESULT_OK) {
                return;
            }
            offset += sizeof(yawPose);
            float rollPose = provider.ConsumeFloatingPoint<float>();
            int32_t retRollPose = memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &rollPose, sizeof(rollPose));
            if (retRollPose != RESULT_OK) {
                return;
            }
            offset += sizeof(rollPose);
            float pitchPose = provider.ConsumeFloatingPoint<float>();
            int32_t retPitchPose =
                memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &pitchPose, sizeof(pitchPose));
            if (retPitchPose != RESULT_OK) {
                return;
            }
        }
    }
    cmd.TriggerResponse(nullptr);
    cmd.TriggerResponse(dataBuffer);
    DeviceCoordinateInfo params = cmd.GetParams();
    uint8_t retResult = cmd.GetResult();
    (void)params;
    (void)retResult;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzFullWorkflow(provider);
    return 0;
}
} // namespace