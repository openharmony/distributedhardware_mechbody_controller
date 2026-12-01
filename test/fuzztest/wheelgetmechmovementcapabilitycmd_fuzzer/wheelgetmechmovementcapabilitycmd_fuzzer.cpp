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
#include "wheelgetmechmovementcapabilitycmd_fuzzer.h"
#include "mc_wheel_get_mech_movement_capability_cmd.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_types.h"
#include <memory>
#include <securec.h>

using namespace OHOS;
using namespace OHOS::MechBodyController;

namespace {
constexpr uint32_t MAX_CAPABILITY_BIT = 2006;

void FuzzSetCapability(FuzzedDataProvider &provider)
{
    WheelGetMechMovementCapabilityCmd cmd;
    uint32_t cap = provider.ConsumeIntegralInRange<uint32_t>(0, MAX_CAPABILITY_BIT - 1);
    cmd.SetCapability(cap);
}

void FuzzSetCapabilityBitValue(FuzzedDataProvider &provider)
{
    WheelGetMechMovementCapabilityCmd cmd;
    uint8_t value = provider.ConsumeIntegral<uint8_t>();
    uint8_t index = provider.ConsumeIntegral<uint8_t>();
    uint32_t maxStart = (MAX_CAPABILITY_BIT > static_cast<uint32_t>(index) * 8 + 7)
        ? (MAX_CAPABILITY_BIT - static_cast<uint32_t>(index) * 8 - 8) : 0;
    uint32_t start = provider.ConsumeIntegralInRange<uint32_t>(0, maxStart);
    cmd.SetCapabilityBitValue(start, value, index);
}
} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    FuzzSetCapability(provider);
    FuzzSetCapabilityBitValue(provider);
    return 0;
}