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

#include "mcactiongimbalfeaturecontrolcmd_fuzzer.h"

#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <memory>
#include <securec.h>

#include "mc_action_gimbal_feature_control_cmd.h"
#include "mc_data_buffer.h"

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_50 = 50;

namespace OHOS {
namespace MechBodyController {

void ActionGimbalFeatureControlCmdConstructorFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    ActionControlParams params;
    params.controlReq = provider.ConsumeIntegral<uint8_t>();
    params.timeOut = provider.ConsumeIntegral<uint16_t>();
    params.yawControl = provider.ConsumeIntegral<uint32_t>();
    params.pitchControl = provider.ConsumeIntegral<uint32_t>();
    params.rollControl = provider.ConsumeIntegral<uint32_t>();

    ActionGimbalFeatureControlCmd cmd(params);

    uint8_t cmdSet = cmd.GetCmdSet();
    uint8_t cmdId = cmd.GetCmdId();
    uint16_t reqSize = cmd.GetReqSize();
    uint16_t rspSize = cmd.GetRspSize();
    uint32_t timeoutMs = cmd.GetTimeoutMs();
    int32_t retryTimes = cmd.GetRetryTimes();
    bool needResponse = cmd.NeedResponse();

    (void)cmdSet;
    (void)cmdId;
    (void)reqSize;
    (void)rspSize;
    (void)timeoutMs;
    (void)retryTimes;
    (void)needResponse;
}

void ActionGimbalFeatureControlCmdMarshalFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    ActionControlParams params;
    params.controlReq = provider.ConsumeIntegral<uint8_t>();
    params.timeOut = provider.ConsumeIntegral<uint16_t>();
    params.yawControl = provider.ConsumeIntegral<uint32_t>();
    params.pitchControl = provider.ConsumeIntegral<uint32_t>();
    params.rollControl = provider.ConsumeIntegral<uint32_t>();

    ActionGimbalFeatureControlCmd cmd(params);
    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        size_t bufferSize = buffer->Size();
        (void)bufferSize;
    }
}

void ActionGimbalFeatureControlCmdTriggerResponseFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    ActionControlParams params;
    params.controlReq = provider.ConsumeIntegral<uint8_t>();
    params.timeOut = provider.ConsumeIntegral<uint16_t>();
    params.yawControl = provider.ConsumeIntegral<uint32_t>();
    params.pitchControl = provider.ConsumeIntegral<uint32_t>();
    params.rollControl = provider.ConsumeIntegral<uint32_t>();

    ActionGimbalFeatureControlCmd cmd(params);

    bool shouldSetNull = provider.ConsumeBool();
    std::shared_ptr<MechDataBuffer> dataBuffer;
    if (!shouldSetNull) {
        size_t dataSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_50);
        dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
        if (dataBuffer != nullptr && dataSize > 0) {
            dataBuffer->SetRange(0, dataSize);
            auto bytes = provider.ConsumeBytes<uint8_t>(dataSize);
            if (!bytes.empty() && dataBuffer->Data() != nullptr) {
                (void)memcpy_s(dataBuffer->Data(), dataBuffer->Capacity(), bytes.data(), bytes.size());
            }
        }
    }

    cmd.TriggerResponse(dataBuffer);
}

void ActionGimbalFeatureControlCmdGetParamsFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    ActionControlParams params;
    params.controlReq = provider.ConsumeIntegral<uint8_t>();
    params.timeOut = provider.ConsumeIntegral<uint16_t>();
    params.yawControl = provider.ConsumeIntegral<uint32_t>();
    params.pitchControl = provider.ConsumeIntegral<uint32_t>();
    params.rollControl = provider.ConsumeIntegral<uint32_t>();

    ActionGimbalFeatureControlCmd cmd(params);

    const ActionControlParams &retParams = cmd.GetParams();

    (void)retParams;
}

void ActionGimbalFeatureControlCmdWithCallbackFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    ActionControlParams params;
    params.controlReq = provider.ConsumeIntegral<uint8_t>();
    params.timeOut = provider.ConsumeIntegral<uint16_t>();
    params.yawControl = provider.ConsumeIntegral<uint32_t>();
    params.pitchControl = provider.ConsumeIntegral<uint32_t>();
    params.rollControl = provider.ConsumeIntegral<uint32_t>();

    ActionGimbalFeatureControlCmd cmd(params);

    bool shouldSetCallback = provider.ConsumeBool();
    if (shouldSetCallback) {
        cmd.SetResponseCallback([]() {
            // Callback function
        });
    }

    bool shouldSetNull = provider.ConsumeBool();
    std::shared_ptr<MechDataBuffer> dataBuffer;
    if (!shouldSetNull) {
        size_t dataSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_50);
        dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
        if (dataBuffer != nullptr && dataSize > 0) {
            dataBuffer->SetRange(0, dataSize);
            auto bytes = provider.ConsumeBytes<uint8_t>(dataSize);
            if (!bytes.empty() && dataBuffer->Data() != nullptr) {
                (void)memcpy_s(dataBuffer->Data(), dataBuffer->Capacity(), bytes.data(), bytes.size());
            }
        }
    }

    cmd.TriggerResponse(dataBuffer);
}

void ActionGimbalFeatureControlCmdFullWorkflowFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    ActionControlParams params;
    params.controlReq = provider.ConsumeIntegral<uint8_t>();
    params.timeOut = provider.ConsumeIntegral<uint16_t>();
    params.yawControl = provider.ConsumeIntegral<uint32_t>();
    params.pitchControl = provider.ConsumeIntegral<uint32_t>();
    params.rollControl = provider.ConsumeIntegral<uint32_t>();

    ActionGimbalFeatureControlCmd cmd(params);

    auto buffer = cmd.Marshal();

    bool shouldSetCallback = provider.ConsumeBool();
    if (shouldSetCallback) {
        cmd.SetResponseCallback([]() {
            // Callback function
        });
    }

    bool shouldSetNull = provider.ConsumeBool();
    std::shared_ptr<MechDataBuffer> dataBuffer;
    if (!shouldSetNull) {
        size_t dataSize = provider.ConsumeIntegralInRange<size_t>(FUZZ_VAL_0, FUZZ_VAL_50);
        dataBuffer = std::make_shared<MechDataBuffer>(dataSize);
        if (dataBuffer != nullptr && dataSize > 0) {
            dataBuffer->SetRange(0, dataSize);
            auto bytes = provider.ConsumeBytes<uint8_t>(dataSize);
            if (!bytes.empty() && dataBuffer->Data() != nullptr) {
                (void)memcpy_s(dataBuffer->Data(), dataBuffer->Capacity(), bytes.data(), bytes.size());
            }
        }
    }

    cmd.TriggerResponse(dataBuffer);

    const ActionControlParams &retParams = cmd.GetParams();
    (void)retParams;
}

void ActionGimbalFeatureControlCmdBoundaryFuzzTest(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    // Test boundary values for joystick bit operations
    ActionControlParams params;
    params.controlReq = provider.ConsumeIntegral<uint8_t>();
    params.timeOut = provider.ConsumeIntegral<uint16_t>();

    // Test with 0xFF boundary for each control (since only 8 bits are used)
    params.yawControl = provider.ConsumeBool() ? 0xFF : provider.ConsumeIntegral<uint32_t>();
    params.pitchControl = provider.ConsumeBool() ? 0xFF : provider.ConsumeIntegral<uint32_t>();
    params.rollControl = provider.ConsumeBool() ? 0xFF : provider.ConsumeIntegral<uint32_t>();
    ActionGimbalFeatureControlCmd cmd(params);

    auto buffer = cmd.Marshal();
    if (buffer != nullptr) {
        cmd.TriggerResponse(nullptr);
        cmd.TriggerResponse(buffer);
    }

    const ActionControlParams &retParams = cmd.GetParams();
    (void)retParams;
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    OHOS::MechBodyController::ActionGimbalFeatureControlCmdConstructorFuzzTest(data, size);
    OHOS::MechBodyController::ActionGimbalFeatureControlCmdMarshalFuzzTest(data, size);
    OHOS::MechBodyController::ActionGimbalFeatureControlCmdTriggerResponseFuzzTest(data, size);
    OHOS::MechBodyController::ActionGimbalFeatureControlCmdGetParamsFuzzTest(data, size);
    OHOS::MechBodyController::ActionGimbalFeatureControlCmdWithCallbackFuzzTest(data, size);
    OHOS::MechBodyController::ActionGimbalFeatureControlCmdFullWorkflowFuzzTest(data, size);
    OHOS::MechBodyController::ActionGimbalFeatureControlCmdBoundaryFuzzTest(data, size);
    return 0;
}