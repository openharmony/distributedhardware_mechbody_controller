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

#include "register_mech_state_info_cmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <memory>
#include <securec.h>

#include "mc_register_mech_state_info_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"

namespace OHOS {
namespace MechBodyController {

static void FuzzRegisterMechStateInfoCmd(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    RegisterMechStateInfoCmd cmd;
    auto marshalBuffer = cmd.Marshal();
    size_t dataSize = 7; // RPT_SIZE + BIT_OFFSET_2 = 5 + 2
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        uint8_t mechMode = provider.ConsumeIntegral<uint8_t>();
        bool isCaptureVertical = provider.ConsumeBool();
        bool isPhoneOn = provider.ConsumeBool();
        dataBuffer->AppendUint8(0);
        dataBuffer->AppendUint8(0);
        dataBuffer->AppendUint8(mechMode);
        dataBuffer->AppendUint8(static_cast<uint8_t>(isCaptureVertical));
        dataBuffer->AppendUint8(static_cast<uint8_t>(isPhoneOn));
        cmd.TriggerResponse(dataBuffer);
        cmd.Unmarshal(dataBuffer);
        uint8_t retResult = cmd.GetResult();
        MechStateInfo mechStateInfo = cmd.GetInfo();
        (void)retResult;
        (void)mechStateInfo;
    }
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::FuzzRegisterMechStateInfoCmd(data, size);
    return 0;
}