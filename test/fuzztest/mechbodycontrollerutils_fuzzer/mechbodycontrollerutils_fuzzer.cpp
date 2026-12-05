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

#include "mechbodycontrollerutils_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fuzzer/FuzzedDataProvider.h>
#include <string>
#include <cmath>

#include "mechbody_controller_utils.h"

// Named constants for codecheck G.CNS.02 compliance
static constexpr uint32_t FUZZ_VAL_0 = 0;
static constexpr uint32_t FUZZ_VAL_1 = 1;
static constexpr uint32_t FUZZ_VAL_2 = 2;
static constexpr uint32_t FUZZ_VAL_3 = 3;
static constexpr uint32_t FUZZ_VAL_4 = 4;

namespace OHOS {
using namespace OHOS::MechBodyController;

void GetAnonymStrFuzzTest(FuzzedDataProvider &fdp)
{
    std::string value = fdp.ConsumeRandomLengthString(256);
    GetAnonymStr(value);
}

void GetAnonymInt32FuzzTest(FuzzedDataProvider &fdp)
{
    int32_t value = fdp.ConsumeIntegral<int32_t>();
    GetAnonymInt32(value);
}

void GetAnonymUint32FuzzTest(FuzzedDataProvider &fdp)
{
    uint32_t value = fdp.ConsumeIntegral<uint32_t>();
    GetAnonymUint32(value);
}

void RadToDegreeFuzzTest(FuzzedDataProvider &fdp)
{
    float value = fdp.ConsumeFloatingPoint<float>();
    RadToDegree(value);
}
}

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if ((data == nullptr) || (size == 0)) {
        return 0;
    }
    FuzzedDataProvider fdp(data, size);
    uint8_t funcIndex = fdp.ConsumeIntegral<uint8_t>() % FUZZ_VAL_4;
    switch (funcIndex) {
        case FUZZ_VAL_0:
            OHOS::GetAnonymStrFuzzTest(fdp);
            break;
        case FUZZ_VAL_1:
            OHOS::GetAnonymInt32FuzzTest(fdp);
            break;
        case FUZZ_VAL_2:
            OHOS::GetAnonymUint32FuzzTest(fdp);
            break;
        case FUZZ_VAL_3:
            OHOS::RadToDegreeFuzzTest(fdp);
            break;
        default:
            break;
    }
    return 0;
}