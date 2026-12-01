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
#include "normalsetmechprotocolvercmd_fuzzer.h"
#include "mc_normal_set_mech_protocol_ver_cmd.h"
#include "mc_data_buffer.h"
#include <memory>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {

void FuzzMarshalMethod(FuzzedDataProvider &provider)
{
    uint8_t protocolVer = provider.ConsumeIntegral<uint8_t>();
    NormalSetMechProtocolVerCmd cmd(protocolVer);
    auto buffer = cmd.Marshal();
    (void)buffer;
}

void FuzzTriggerResponse(FuzzedDataProvider &provider)
{
    uint8_t protocolVer = provider.ConsumeIntegral<uint8_t>();
    NormalSetMechProtocolVerCmd cmd(protocolVer);

    cmd.TriggerResponse(nullptr);
    cmd.TriggerResponse(std::make_shared<MechDataBuffer>(1));
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzMarshalMethod(provider);
    FuzzTriggerResponse(provider);
    return 0;
}