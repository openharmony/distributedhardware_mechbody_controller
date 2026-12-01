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

#include "mcgetmechcameratrackinglayoutcmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <memory>
#include <securec.h>

#include "mc_get_mech_camera_tracking_layout_cmd.h"
#include "mc_data_buffer.h"

namespace OHOS {
namespace MechBodyController {

void GetMechCameraTrackingLayoutCmdFullWorkflowFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    GetMechCameraTrackingLayoutCmd cmd;
    auto buffer = cmd.Marshal();
    // Construct valid response data
    size_t dataSize = 14;
    auto dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, 0);

        uint8_t result = provider.ConsumeIntegral<uint8_t>();
        uint8_t resultType = 0x02;
        uint8_t resultLength = 9;
        uint8_t controlBit = provider.ConsumeIntegral<uint8_t>();
        float offsetX = provider.ConsumeFloatingPoint<float>();
        float offsetY = provider.ConsumeFloatingPoint<float>();

        dataBuffer->AppendUint8(0);
        dataBuffer->AppendUint8(0);
        dataBuffer->AppendUint8(result);
        dataBuffer->AppendUint8(resultType);
        dataBuffer->AppendUint8(resultLength);
        dataBuffer->AppendUint8(controlBit);
        dataBuffer->AppendFloat(offsetX);
        dataBuffer->AppendFloat(offsetY);
        cmd.TriggerResponse(dataBuffer);
        const LayoutParams &params = cmd.GetParams();
        uint8_t retResult = cmd.GetResult();
        (void)params;
        (void)retResult;
    }
}
} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::GetMechCameraTrackingLayoutCmdFullWorkflowFuzzTest(data, size);
    return 0;
}