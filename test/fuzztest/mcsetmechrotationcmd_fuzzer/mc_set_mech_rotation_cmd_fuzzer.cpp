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

#include "mc_set_mech_rotation_cmd_fuzzer.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <memory>
#include <securec.h>
#include <fuzzer/FuzzedDataProvider.h>

#include "mc_set_mech_rotation_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"
#include "mechbody_controller_enums.h"

namespace OHOS {
namespace MechBodyController {

static void FuzzSetMechRotationCmd(const uint8_t* data, size_t size)
{
    FuzzedDataProvider provider(data, size);

    // 构造 RotateParam 参数
    RotateParam params;
    params.degree.yaw = provider.ConsumeFloatingPoint<float>();
    params.degree.roll = provider.ConsumeFloatingPoint<float>();
    params.degree.pitch = provider.ConsumeFloatingPoint<float>();
    params.duration = provider.ConsumeIntegral<int32_t>();
    params.isRelative = provider.ConsumeBool();
    params.taskId = provider.ConsumeIntegral<uint8_t>();
    params.forwardSpeed = provider.ConsumeIntegral<int16_t>();
    params.turningSpeed = provider.ConsumeFloatingPoint<float>();

    // 创建 SetMechRotationCmd 对象
    SetMechRotationCmd cmd(params);

    // 测试 Marshal 方法
    auto buffer = cmd.Marshal();

    // 测试 GetParams 方法
    const RotateParam& retrievedParams = cmd.GetParams();
    (void)retrievedParams;

    // 测试 GetResult 方法
    uint8_t result = cmd.GetResult();
    (void)result;

    // 测试 TriggerResponse 方法
    bool shouldSetNull = provider.ConsumeBool();
    if (!shouldSetNull && buffer != nullptr) {
        // 创建一个有效的响应 buffer
        size_t responseSize = SetMechRotationCmd::RSP_SIZE + BIT_OFFSET_2;
        auto responseBuffer = std::make_shared<MechDataBuffer>(responseSize);
        if (responseBuffer != nullptr) {
            cmd.TriggerResponse(responseBuffer);
        }
    }

    // 测试 TriggerResponse with nullptr
    cmd.TriggerResponse(nullptr);

    // 测试 TriggerResponse with small buffer
    if (buffer != nullptr && buffer->Size() > 0) {
        auto smallBuffer = std::make_shared<MechDataBuffer>(1);
        if (smallBuffer != nullptr) {
            cmd.TriggerResponse(smallBuffer);
        }
    }
}

} // namespace MechBodyController
} // namespace OHOS

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    OHOS::MechBodyController::FuzzSetMechRotationCmd(data, size);
    return 0;
}