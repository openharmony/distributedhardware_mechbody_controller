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
#include "mcgetmechprotocolvercmd_fuzzer.h"
#include "mc_get_mech_protocol_ver_cmd.h"
#include "mc_data_buffer.h"

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {
constexpr size_t RSP_SIZE = 3;
constexpr size_t BIT_OFFSET_2 = 2;
constexpr size_t EXTRA_BUFFER_SIZE = 10;
constexpr uint8_t HEADER_BYTE = 0x02;

void FuzzFullWorkflow(FuzzedDataProvider &provider)
{
    GetMechProtocolVerCmd cmd;
    auto marshalBuffer = cmd.Marshal();
    cmd.TriggerResponse(nullptr);
    size_t totalSize = RSP_SIZE + BIT_OFFSET_2;
    auto buffer = std::make_shared<MechDataBuffer>(totalSize + EXTRA_BUFFER_SIZE);
    if (buffer != nullptr) {
        buffer->AppendUint8(HEADER_BYTE);
        buffer->AppendUint8(HEADER_BYTE);
        for (size_t i = 0; i < RSP_SIZE; ++i) {
            buffer->AppendUint8(provider.ConsumeIntegral<uint8_t>());
        }
        cmd.TriggerResponse(buffer);
        uint8_t params = cmd.GetParams();
        uint8_t result = cmd.GetResult();
        (void)params;
        (void)result;
    }
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzFullWorkflow(provider);
    return 0;
}