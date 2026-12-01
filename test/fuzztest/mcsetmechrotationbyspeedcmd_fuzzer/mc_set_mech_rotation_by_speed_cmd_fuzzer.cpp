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

#include "mc_set_mech_rotation_by_speed_cmd_fuzzer.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <memory>
#include <securec.h>
#include <fuzzer/FuzzedDataProvider.h>

#include "mc_set_mech_rotation_by_speed_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"
#include "mechbody_controller_enums.h"

namespace OHOS {
namespace MechBodyController {

static void FuzzSetMechRotationBySpeedCmd(const uint8_t* data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    RotateBySpeedParam params;
    params.speed.yawSpeed = provider.ConsumeFloatingPoint<float>();
    params.speed.rollSpeed = provider.ConsumeFloatingPoint<float>();
    params.speed.pitchSpeed = provider.ConsumeFloatingPoint<float>();
    params.duration = provider.ConsumeFloatingPoint<float>();
    params.taskId = provider.ConsumeIntegral<uint16_t>();
    SetMechRotationBySpeedCmd cmd(params);
    auto buffer = cmd.Marshal();
    size_t dataSize = 4;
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
            uint8_t limitInfo = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data() + offset, dataSize - offset, &limitInfo, sizeof(limitInfo));
        }
    }
    cmd.TriggerResponse(nullptr);
    cmd.TriggerResponse(dataBuffer);
    const RotateBySpeedParam& retrievedParams = cmd.GetParams();
    const RotationAxesStatus& status = cmd.GetRotationAxesStatus();
    uint8_t result = cmd.GetResult();
    (void)retrievedParams;
    (void)status;
    (void)result;
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    OHOS::MechBodyController::FuzzSetMechRotationBySpeedCmd(data, size);
    return 0;
}