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

#include "set_mech_rotation_trace_cmd_fuzzer.h"
#include <securec.h>
#include <fuzzer/FuzzedDataProvider.h>
#include <vector>
#include <memory>
#include "mc_set_mech_rotation_trace_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_15 = 15;

namespace OHOS {
namespace MechBodyController {

static EulerAngles ConstructEulerAngles(FuzzedDataProvider& provider)
{
    EulerAngles angles;
    angles.yaw = provider.ConsumeFloatingPoint<float>();
    angles.roll = provider.ConsumeFloatingPoint<float>();
    angles.pitch = provider.ConsumeFloatingPoint<float>();
    return angles;
}

static RotateParam ConstructRotateParam(FuzzedDataProvider& provider)
{
    RotateParam param;
    param.degree = ConstructEulerAngles(provider);
    param.duration = provider.ConsumeIntegral<int32_t>();
    param.isRelative = provider.ConsumeBool();
    param.taskId = provider.ConsumeIntegral<uint8_t>();
    param.forwardSpeed = provider.ConsumeIntegral<int16_t>();
    param.turningSpeed = provider.ConsumeFloatingPoint<float>();
    return param;
}

void TestConstructorAndMarshal(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    size_t vectorSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_15);
    std::vector<RotateParam> params;

    for (size_t i = 0; i < vectorSize; ++i) {
        params.push_back(ConstructRotateParam(provider));
    }

    SetMechRotationTraceCmd cmd(params);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        (void)buffer->Size();
        (void)buffer->Data();
    }

    const std::vector<RotateParam>& retrievedParams = cmd.GetParams();
    (void)retrievedParams.size();
}

void TestTriggerResponse(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    size_t vectorSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_15);
    std::vector<RotateParam> params;

    for (size_t i = 0; i < vectorSize; ++i) {
        params.push_back(ConstructRotateParam(provider));
    }

    SetMechRotationTraceCmd cmd(params);

    bool callbackCalled = false;
    cmd.SetResponseCallback([&callbackCalled]() {
        callbackCalled = true;
    });

    cmd.TriggerResponse(nullptr);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        cmd.TriggerResponse(buffer);
    }

    uint8_t result = cmd.GetResult();
    (void)result;

    (void)callbackCalled;
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (data == nullptr || size == 0) {
        return 0;
    }

    OHOS::MechBodyController::TestConstructorAndMarshal(data, size);
    OHOS::MechBodyController::TestTriggerResponse(data, size);

    return 0;
}