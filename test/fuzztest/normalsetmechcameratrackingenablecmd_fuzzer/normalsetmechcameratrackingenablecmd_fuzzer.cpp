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
#include "normalsetmechcameratrackingenablecmd_fuzzer.h"
#include "mc_normal_set_mech_camera_tracking_enable_cmd.h"
#include "mc_data_buffer.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

constexpr size_t RSP_SIZE = 1;
constexpr size_t BIT_OFFSET_2 = 2;

void FuzzMarshalMethod(FuzzedDataProvider &provider)
{
    MechTrackingStatus status = static_cast<MechTrackingStatus>(provider.ConsumeIntegral<uint8_t>());
    NormalSetMechCameraTrackingEnableCmd cmd(status);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzTriggerResponseWithData(FuzzedDataProvider &provider)
{
    MechTrackingStatus status = static_cast<MechTrackingStatus>(provider.ConsumeIntegral<uint8_t>());
    NormalSetMechCameraTrackingEnableCmd cmd(status);

    size_t dataSize = RSP_SIZE + BIT_OFFSET_2;
    std::shared_ptr<MechDataBuffer> dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
    if (dataBuffer != nullptr) {
        dataBuffer->SetRange(0, dataSize);
        if (dataBuffer->Data() != nullptr) {
            uint8_t result = provider.ConsumeIntegral<uint8_t>();
            memcpy_s(dataBuffer->Data(), dataSize, &result, sizeof(result));
        }
    }
    cmd.TriggerResponse(dataBuffer);
}

void FuzzGetters(FuzzedDataProvider &provider)
{
    MechTrackingStatus status = static_cast<MechTrackingStatus>(provider.ConsumeIntegral<uint8_t>());
    NormalSetMechCameraTrackingEnableCmd cmd(status);

    MechTrackingStatus resultStatus = cmd.GetStatus();
    uint8_t result = cmd.GetResult();
    (void)resultStatus;
    (void)result;
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzMarshalMethod(provider);
    FuzzTriggerResponseWithData(provider);
    FuzzGetters(provider);
    return 0;
}