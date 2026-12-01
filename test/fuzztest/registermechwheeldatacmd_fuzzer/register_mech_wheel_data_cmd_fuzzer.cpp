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

#include "register_mech_wheel_data_cmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include <securec.h>

#include "mc_register_mech_wheel_data_cmd.h"
#include "mc_data_buffer.h"

namespace OHOS {
namespace MechBodyController {

static constexpr size_t MIN_BUFFER_SIZE = 7;  // BIT_OFFSET_2 + RPT_SIZE = 2 + 5 = 7

static void FuzzRegisterMechWheelDataCmd(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    RegisterMechWheelDataCmd cmd;

    auto marshalBuffer = cmd.Marshal();
    if (marshalBuffer != nullptr) {
        (void)marshalBuffer->Size();
    }

    bool shouldSetNull = provider.ConsumeBool();
    std::shared_ptr<MechDataBuffer> unmarshalBuffer = nullptr;

    if (!shouldSetNull && size >= MIN_BUFFER_SIZE) {
        unmarshalBuffer = std::make_shared<MechDataBuffer>(MIN_BUFFER_SIZE);
        if (unmarshalBuffer != nullptr) {
            unmarshalBuffer->AppendUint8(0x02);
            unmarshalBuffer->AppendUint8(0x44);

            int16_t degree = provider.ConsumeIntegral<int16_t>();
            int16_t speed = provider.ConsumeIntegral<int16_t>();
            uint8_t speedRatio = provider.ConsumeIntegral<uint8_t>();

            unmarshalBuffer->AppendInt16(degree);
            unmarshalBuffer->AppendInt16(speed);
            unmarshalBuffer->AppendUint8(speedRatio);

            (void)cmd.Unmarshal(unmarshalBuffer);

            const WheelData &wheelData = cmd.GetWheelData();
            (void)wheelData.degree;
            (void)wheelData.speed;
            (void)wheelData.speed_ratio;

            (void)cmd.GetResult();
        }
    }

    if (shouldSetNull) {
        (void)cmd.Unmarshal(nullptr);
    }

    std::shared_ptr<MechDataBuffer> responseBuffer = nullptr;
    if (!shouldSetNull && size > 0) {
        responseBuffer = std::make_shared<MechDataBuffer>(1);
        if (responseBuffer != nullptr) {
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            responseBuffer->AppendUint8(result);
        }
    }
    cmd.TriggerResponse(responseBuffer);

    cmd.SetResponseCallback([]() {
    });

    cmd.TriggerResponse(responseBuffer);
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::FuzzRegisterMechWheelDataCmd(data, size);
    return 0;
}