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

#ifndef MC_ACTION_GIMBAL_FEATURE_CONTROL_CMD_FUZZER_H
#define MC_ACTION_GIMBAL_FEATURE_CONTROL_CMD_FUZZER_H

#define FUZZ_PROJECT_NAME "mcactiongimbalfeaturecontrolcmd_fuzzer"

#include <cstddef>
#include <cstdint>

namespace OHOS {
namespace MechBodyController {

void ActionGimbalFeatureControlCmdConstructorFuzzTest(const uint8_t *data, size_t size);
void ActionGimbalFeatureControlCmdMarshalFuzzTest(const uint8_t *data, size_t size);
void ActionGimbalFeatureControlCmdTriggerResponseFuzzTest(const uint8_t *data, size_t size);
void ActionGimbalFeatureControlCmdGetParamsFuzzTest(const uint8_t *data, size_t size);
void ActionGimbalFeatureControlCmdWithCallbackFuzzTest(const uint8_t *data, size_t size);
void ActionGimbalFeatureControlCmdFullWorkflowFuzzTest(const uint8_t *data, size_t size);
void ActionGimbalFeatureControlCmdBoundaryFuzzTest(const uint8_t *data, size_t size);

} // namespace MechBodyController
} // namespace OHOS

#endif // MC_ACTION_GIMBAL_FEATURE_CONTROL_CMD_FUZZER_H