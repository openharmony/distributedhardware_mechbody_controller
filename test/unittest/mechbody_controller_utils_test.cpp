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

#include <gtest/gtest.h>
#include <cmath>

#include "mechbody_controller_utils_test.h"
#include "mechbody_controller_utils.h"
#include "mechbody_controller_log.h"

namespace OHOS {
namespace MechBodyController {
constexpr size_t MASKED_STRING_LEN = 8;
constexpr size_t LONG_MASKED_STRING_LEN = 14;
constexpr size_t PREFIX_SUFFIX_LEN = 4;

void MechBodyControllerUtilsTest::SetUpTestCase() {}

void MechBodyControllerUtilsTest::TearDownTestCase() {}

void MechBodyControllerUtilsTest::SetUp() {}

void MechBodyControllerUtilsTest::TearDown() {}

/*
 * @tc.name: GetAnonymStr_EmptyString
 * @tc.desc: Test GetAnonymStr with empty string
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_EmptyString)
{
    std::string emptyStr = "";
    std::string result = GetAnonymStr(emptyStr);
    EXPECT_EQ(result, "******");
}

/*
 * @tc.name: GetAnonymStr_ShortString
 * @tc.desc: Test GetAnonymStr with string length < INT32_MIN_ID_LEN (6)
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_ShortString)
{
    std::string shortStr = "abcde";
    std::string result = GetAnonymStr(shortStr);
    EXPECT_EQ(result, "******");
}

/*
 * @tc.name: GetAnonymStr_MinLength
 * @tc.desc: Test GetAnonymStr with string length = INT32_MIN_ID_LEN (6)
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_MinLength)
{
    std::string minStr = "abcdef";
    std::string result = GetAnonymStr(minStr);
    EXPECT_EQ(result.length(), MASKED_STRING_LEN);  // first + 6 stars + last
    EXPECT_EQ(result[0], minStr[0]);
    EXPECT_EQ(result[result.length() - 1], minStr[minStr.length() - 1]);
}

/*
 * @tc.name: GetAnonymStr_MediumString
 * @tc.desc: Test GetAnonymStr with INT32_MIN_ID_LEN < length <= INT32_SHORT_ID_LEN (20)
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_MediumString)
{
    std::string mediumStr = "abcdefghijklmn";
    std::string result = GetAnonymStr(mediumStr);
    EXPECT_EQ(result.length(), MASKED_STRING_LEN);  // first + 6 stars + last
    EXPECT_EQ(result[0], mediumStr[0]);
    EXPECT_EQ(result[result.length() - 1], mediumStr[mediumStr.length() - 1]);
}

/*
 * @tc.name: GetAnonymStr_ShortIdLength
 * @tc.desc: Test GetAnonymStr with string length = INT32_SHORT_ID_LEN (20)
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_ShortIdLength)
{
    std::string shortIdStr = "abcdefghijklmnopqrst";
    std::string result = GetAnonymStr(shortIdStr);
    EXPECT_EQ(result.length(), MASKED_STRING_LEN);  // first + 6 stars + last
    EXPECT_EQ(result[0], shortIdStr[0]);
    EXPECT_EQ(result[result.length() - 1], shortIdStr[shortIdStr.length() - 1]);
}

/*
 * @tc.name: GetAnonymStr_LongString
 * @tc.desc: Test GetAnonymStr with string length > INT32_SHORT_ID_LEN (20)
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_LongString)
{
    std::string longStr = "abcdefghijklmnopqrstuvwxyz1234567890";
    std::string result = GetAnonymStr(longStr);
    EXPECT_EQ(result.length(), LONG_MASKED_STRING_LEN);  // 4 + 6 + 4
    EXPECT_EQ(result.substr(0, PREFIX_SUFFIX_LEN), longStr.substr(0, PREFIX_SUFFIX_LEN));
    EXPECT_EQ(result.substr(result.length() - PREFIX_SUFFIX_LEN), longStr.substr(longStr.length() - PREFIX_SUFFIX_LEN));
}

/*
 * @tc.name: GetAnonymStr_VeryLongString
 * @tc.desc: Test GetAnonymStr with very long string
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_VeryLongString)
{
    std::string veryLongStr = "abcdefghijklmnopqrstuvwxyz1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string result = GetAnonymStr(veryLongStr);
    EXPECT_EQ(result.length(), LONG_MASKED_STRING_LEN);  // 4 + 6 + 4
    EXPECT_EQ(result.substr(0, PREFIX_SUFFIX_LEN), veryLongStr.substr(0, PREFIX_SUFFIX_LEN));
    EXPECT_EQ(result.substr(result.length() - PREFIX_SUFFIX_LEN),
        veryLongStr.substr(veryLongStr.length() - PREFIX_SUFFIX_LEN));
}

/*
 * @tc.name: GetAnonymStr_SpecialChars
 * @tc.desc: Test GetAnonymStr with special characters
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymStr_SpecialChars)
{
    std::string specialStr = "AA:BB:CC:DD:EE:FF";
    std::string result = GetAnonymStr(specialStr);
    EXPECT_EQ(result.length(), MASKED_STRING_LEN);  // first + 6 stars + last
    EXPECT_EQ(result[0], specialStr[0]);
    EXPECT_EQ(result[result.length() - 1], specialStr[specialStr.length() - 1]);
}

/*
 * @tc.name: GetAnonymInt32_Zero
 * @tc.desc: Test GetAnonymInt32 with zero
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymInt32_Zero)
{
    std::string result = GetAnonymInt32(0);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "0");
}

/*
 * @tc.name: GetAnonymInt32_Positive
 * @tc.desc: Test GetAnonymInt32 with positive integer
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymInt32_Positive)
{
    std::string result = GetAnonymInt32(123456);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "123456");
}

/*
 * @tc.name: GetAnonymInt32_Negative
 * @tc.desc: Test GetAnonymInt32 with negative integer
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymInt32_Negative)
{
    std::string result = GetAnonymInt32(-123456);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "-123456");
}

/*
 * @tc.name: GetAnonymInt32_LargeValue
 * @tc.desc: Test GetAnonymInt32 with large value
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymInt32_LargeValue)
{
    std::string result = GetAnonymInt32(2147483647);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "2147483647");
}

/*
 * @tc.name: GetAnonymInt32_SmallNegative
 * @tc.desc: Test GetAnonymInt32 with small negative value
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymInt32_SmallNegative)
{
    std::string result = GetAnonymInt32(-2147483648);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "-2147483648");
}

/*
 * @tc.name: GetAnonymUint32_Zero
 * @tc.desc: Test GetAnonymUint32 with zero
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymUint32_Zero)
{
    std::string result = GetAnonymUint32(0);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "0");
}

/*
 * @tc.name: GetAnonymUint32_SmallValue
 * @tc.desc: Test GetAnonymUint32 with small value
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymUint32_SmallValue)
{
    std::string result = GetAnonymUint32(123);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "123");
}

/*
 * @tc.name: GetAnonymUint32_LargeValue
 * @tc.desc: Test GetAnonymUint32 with large value
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, GetAnonymUint32_LargeValue)
{
    std::string result = GetAnonymUint32(4294967295);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "4294967295");
}

/*
 * @tc.name: RadToDegree_Zero
 * @tc.desc: Test RadToDegree with zero radians
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, RadToDegree_Zero)
{
    float result = RadToDegree(0.0f);
    EXPECT_FLOAT_EQ(result, 0.0f);
}

/*
 * @tc.name: RadToDegree_Pi
 * @tc.desc: Test RadToDegree with PI radians
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, RadToDegree_Pi)
{
    float result = RadToDegree(M_PI);
    EXPECT_FLOAT_EQ(result, 180.0f);
}

/*
 * @tc.name: RadToDegree_HalfPi
 * @tc.desc: Test RadToDegree with PI/2 radians
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, RadToDegree_HalfPi)
{
    float result = RadToDegree(M_PI / 2.0f);
    EXPECT_FLOAT_EQ(result, 90.0f);
}

/*
 * @tc.name: RadToDegree_QuarterPi
 * @tc.desc: Test RadToDegree with PI/4 radians
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, RadToDegree_QuarterPi)
{
    float result = RadToDegree(M_PI / 4.0f);
    EXPECT_FLOAT_EQ(result, 45.0f);
}

/*
 * @tc.name: RadToDegree_TwoPi
 * @tc.desc: Test RadToDegree with 2*PI radians
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, RadToDegree_TwoPi)
{
    float result = RadToDegree(2.0f * M_PI);
    EXPECT_FLOAT_EQ(result, 360.0f);
}

/*
 * @tc.name: RadToDegree_Negative
 * @tc.desc: Test RadToDegree with negative radians
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, RadToDegree_Negative)
{
    float result = RadToDegree(-M_PI);
    EXPECT_FLOAT_EQ(result, -180.0f);
}

/*
 * @tc.name: RadToDegree_SmallValue
 * @tc.desc: Test RadToDegree with small value
 * @tc.type: FUNC
 */
TEST_F(MechBodyControllerUtilsTest, RadToDegree_SmallValue)
{
    float result = RadToDegree(0.0174533f);
    EXPECT_NEAR(result, 1.0f, 0.001f);
}

} // namespace MechBodyController
} // namespace OHOS