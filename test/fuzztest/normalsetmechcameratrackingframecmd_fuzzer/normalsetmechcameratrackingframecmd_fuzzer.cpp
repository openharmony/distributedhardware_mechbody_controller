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
#include "normalsetmechcameratrackingframecmd_fuzzer.h"
#include "mc_normal_set_mech_camera_tracking_frame_cmd.h"
#include "mc_data_buffer.h"

using namespace OHOS;
using namespace OHOS::MechBodyController;

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_6 = 6;
static constexpr uint32_t FUZZ_VAL_10 = 10;
static constexpr uint32_t FUZZ_VAL_100 = 100;

namespace {

constexpr size_t BIT_OFFSET_2 = 2;

enum class TestFunctionId {
    FUZZ_CONSTRUCTOR = 0,
    FUZZ_MARSHAL = 1,
    FUZZ_TRIGGER_RESPONSE_WITH_NULL = 2,
    FUZZ_TRIGGER_RESPONSE_WITH_SMALL_BUFFER = 3,
    FUZZ_TRIGGER_RESPONSE_WITH_VALID_DATA = 4,
    FUZZ_GET_PARAMS = 5,
    FUZZ_FULL_WORKFLOW = 6
};

TrackingFrameParams GenerateTrackingFrameParams(FuzzedDataProvider &provider)
{
    TrackingFrameParams params;
    params.targetId = provider.ConsumeIntegral<uint16_t>();
    params.timeStamp = provider.ConsumeIntegral<uint64_t>();
    params.cameraType = static_cast<CameraType>(provider.ConsumeIntegral<uint8_t>());
    params.confidence = static_cast<ConfidenceLevel>(provider.ConsumeIntegral<uint8_t>());
    params.objectType = provider.ConsumeIntegral<uint8_t>();
    params.roi.x = provider.ConsumeFloatingPoint<float>();
    params.roi.y = provider.ConsumeFloatingPoint<float>();
    params.roi.width = provider.ConsumeFloatingPoint<float>();
    params.roi.height = provider.ConsumeFloatingPoint<float>();
    params.fovV = provider.ConsumeFloatingPoint<float>();
    params.fovH = provider.ConsumeFloatingPoint<float>();
    params.isRecording = provider.ConsumeBool();
    params.timeDelay = provider.ConsumeIntegral<uint32_t>();
    return params;
}

void FuzzConstructor(FuzzedDataProvider &provider)
{
    TrackingFrameParams params = GenerateTrackingFrameParams(provider);
    NormalSetMechCameraTrackingFrameCmd cmd(params);
}

void FuzzMarshal(FuzzedDataProvider &provider)
{
    TrackingFrameParams params = GenerateTrackingFrameParams(provider);
    NormalSetMechCameraTrackingFrameCmd cmd(params);
    auto buffer = cmd.Marshal();
}

void FuzzTriggerResponseWithNull(FuzzedDataProvider &provider)
{
    TrackingFrameParams params = GenerateTrackingFrameParams(provider);
    NormalSetMechCameraTrackingFrameCmd cmd(params);
    cmd.TriggerResponse(nullptr);
}

void FuzzTriggerResponseWithSmallBuffer(FuzzedDataProvider &provider)
{
    TrackingFrameParams params = GenerateTrackingFrameParams(provider);
    NormalSetMechCameraTrackingFrameCmd cmd(params);
    size_t bufferSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_10);
    auto buffer = std::make_shared<MechDataBuffer>(bufferSize);
    if (buffer != nullptr) {
        cmd.TriggerResponse(buffer);
    }
}

void FuzzTriggerResponseWithValidData(FuzzedDataProvider &provider)
{
    TrackingFrameParams params = GenerateTrackingFrameParams(provider);
    NormalSetMechCameraTrackingFrameCmd cmd(params);

    size_t bufferSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_100);
    auto buffer = std::make_shared<MechDataBuffer>(bufferSize + BIT_OFFSET_2);
    if (buffer != nullptr) {
        for (size_t i = 0; i < bufferSize; ++i) {
            buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
        }
        cmd.TriggerResponse(buffer);
    }
}

void FuzzGetParams(FuzzedDataProvider &provider)
{
    TrackingFrameParams params = GenerateTrackingFrameParams(provider);
    NormalSetMechCameraTrackingFrameCmd cmd(params);
    const TrackingFrameParams& retrievedParams = cmd.GetParams();
    (void)retrievedParams;
}

void FuzzFullWorkflow(FuzzedDataProvider &provider)
{
    TrackingFrameParams params = GenerateTrackingFrameParams(provider);
    NormalSetMechCameraTrackingFrameCmd cmd(params);

    auto marshalBuffer = cmd.Marshal();

    bool shouldTestNull = provider.ConsumeBool();
    if (shouldTestNull) {
        cmd.TriggerResponse(nullptr);
    } else {
        size_t bufferSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_100);
        auto buffer = std::make_shared<MechDataBuffer>(bufferSize + BIT_OFFSET_2);
        if (buffer != nullptr) {
            for (size_t i = 0; i < bufferSize; ++i) {
                buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
            }
            cmd.TriggerResponse(buffer);
        }
    }

    const TrackingFrameParams& retrievedParams = cmd.GetParams();
    (void)retrievedParams;
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    int32_t testFunctionId = provider.ConsumeIntegralInRange<int32_t>(FUZZ_VAL_0, FUZZ_VAL_6);

    switch (static_cast<TestFunctionId>(testFunctionId)) {
        case TestFunctionId::FUZZ_CONSTRUCTOR:
            FuzzConstructor(provider);
            break;
        case TestFunctionId::FUZZ_MARSHAL:
            FuzzMarshal(provider);
            break;
        case TestFunctionId::FUZZ_TRIGGER_RESPONSE_WITH_NULL:
            FuzzTriggerResponseWithNull(provider);
            break;
        case TestFunctionId::FUZZ_TRIGGER_RESPONSE_WITH_SMALL_BUFFER:
            FuzzTriggerResponseWithSmallBuffer(provider);
            break;
        case TestFunctionId::FUZZ_TRIGGER_RESPONSE_WITH_VALID_DATA:
            FuzzTriggerResponseWithValidData(provider);
            break;
        case TestFunctionId::FUZZ_GET_PARAMS:
            FuzzGetParams(provider);
            break;
        case TestFunctionId::FUZZ_FULL_WORKFLOW:
            FuzzFullWorkflow(provider);
            break;
        default:
            break;
    }

    return 0;
}