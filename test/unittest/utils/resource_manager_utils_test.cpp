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

#include "resource_manager_utils_test.h"

#include "../test_log.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::MechBodyController;

namespace OHOS {
using MechBodyController::ResourceManagerUtils;

void ResourceManagerUtilsTest::SetUpTestCase()
{
    DTEST_LOG << "ResourceManagerUtilsTest::SetUpTestCase" << std::endl;
}

void ResourceManagerUtilsTest::TearDownTestCase()
{
    DTEST_LOG << "ResourceManagerUtilsTest::TearDownTestCase" << std::endl;
}

void ResourceManagerUtilsTest::SetUp()
{
    DTEST_LOG << "ResourceManagerUtilsTest::SetUp" << std::endl;
}

void ResourceManagerUtilsTest::TearDown()
{
    DTEST_LOG << "ResourceManagerUtilsTest::TearDown" << std::endl;
}

/**
 * @tc.name: GetSystemStringByName_001
 * @tc.desc: 测试通过名称获取系统字符串
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetSystemStringByName_001, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_001 begin" << std::endl;

    // When: 通过不存在的名称获取系统字符串
    std::string result = ResourceManagerUtils::GetSystemStringByName("non_existent_resource_name_12345");

    // Then: 返回空字符串（资源不存在）
    EXPECT_TRUE(result.empty());

    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_001 end" << std::endl;
}

/**
 * @tc.name: GetSystemStringByName_002
 * @tc.desc: 测试通过空名称获取系统字符串（边界测试）
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetSystemStringByName_002, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_002 begin" << std::endl;

    // When: 通过空名称获取系统字符串
    std::string result = ResourceManagerUtils::GetSystemStringByName("");

    // Then: 返回空字符串（空名称无效）
    EXPECT_TRUE(result.empty());

    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_002 end" << std::endl;
}

/**
 * @tc.name: GetPixelMapByName_001
 * @tc.desc: 测试通过不存在的名称获取 PixelMap（异常路径测试）
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetPixelMapByName_001, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetPixelMapByName_001 begin" << std::endl;

    // Given: 不存在的资源名称
    std::string nonExistentResource = "nonexistent_icon_resource_12345";

    // When: 通过不存在的名称获取 PixelMap
    std::shared_ptr<Media::PixelMap> pixelMap = ResourceManagerUtils::GetPixelMapByName(nonExistentResource);

    // Then: 返回空指针（资源不存在时GetMediaDataByName失败，ImageSource创建失败）
    EXPECT_EQ(pixelMap, nullptr) << "PixelMap should be null for nonexistent resource";

    DTEST_LOG << "ResourceManagerUtilsTest GetPixelMapByName_001 end" << std::endl;
}

/**
 * @tc.name: GetPixelMapByName_002
 * @tc.desc: 测试通过空名称获取 PixelMap（边界测试）
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetPixelMapByName_002, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetPixelMapByName_002 begin" << std::endl;

    // Given: 空字符串资源名称
    std::string emptyResourceName = "";

    // When: 通过空名称获取 PixelMap
    std::shared_ptr<Media::PixelMap> pixelMap = ResourceManagerUtils::GetPixelMapByName(emptyResourceName);

    // Then: 返回空指针（空名称导致GetMediaDataByName失败）
    EXPECT_EQ(pixelMap, nullptr) << "PixelMap should be null for empty resource name";

    DTEST_LOG << "ResourceManagerUtilsTest GetPixelMapByName_002 end" << std::endl;
}

/**
 * @tc.name: GetSystemStringByName_003
 * @tc.desc: 测试第二次调用GetSystemStringByName时resourceManager_已存在的场景（覆盖37行false分支）
 *           先调用一次使resourceManager_初始化，第二次调用跳过创建直接进入RefreshResConfig
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetSystemStringByName_003, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_003 begin" << std::endl;

    // Given: 重置静态状态，确保首次调用走完整初始化路径
    ResourceManagerUtils::resourceManager_ = nullptr;
    ResourceManagerUtils::resConfig_ = nullptr;

    // 第一次调用：resourceManager_为空，InitResourceManager创建resourceManager_，
    // AddResource失败后返回（不调用RefreshResConfig）
    std::string firstResult = ResourceManagerUtils::GetSystemStringByName("first_call_init");
    EXPECT_TRUE(firstResult.empty());

    // 确认resourceManager_已初始化（CreateResourceManager成功）
    if (ResourceManagerUtils::resourceManager_ == nullptr) {
        GTEST_SKIP() << "CreateResourceManager returned null, cannot test second-call path";
    }

    // When: 第二次调用，resourceManager_非空，InitResourceManager跳过创建，
    // 直接调用RefreshResConfig（覆盖37行false分支和RefreshResConfig正常路径）
    std::string secondResult = ResourceManagerUtils::GetSystemStringByName("second_call_refresh");

    // Then: 不存在的资源名返回空字符串
    EXPECT_TRUE(secondResult.empty());
    // resourceManager_仍然非空
    EXPECT_NE(ResourceManagerUtils::resourceManager_, nullptr);

    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_003 end" << std::endl;
}

/**
 * @tc.name: GetPixelMapByName_003
 * @tc.desc: 测试第二次调用GetPixelMapByName时resourceManager_已存在的场景（覆盖37行false分支）
 *           先调用一次使resourceManager_初始化，第二次调用跳过创建进入RefreshResConfig
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetPixelMapByName_003, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetPixelMapByName_003 begin" << std::endl;

    // Given: 重置静态状态
    ResourceManagerUtils::resourceManager_ = nullptr;
    ResourceManagerUtils::resConfig_ = nullptr;

    // 第一次调用：初始化resourceManager_，AddResource失败后返回
    std::shared_ptr<Media::PixelMap> firstResult = ResourceManagerUtils::GetPixelMapByName("first_init");
    EXPECT_EQ(firstResult, nullptr);

    if (ResourceManagerUtils::resourceManager_ == nullptr) {
        GTEST_SKIP() << "CreateResourceManager returned null, cannot test second-call path";
    }

    // When: 第二次调用，resourceManager_非空，跳过创建，进入RefreshResConfig
    std::shared_ptr<Media::PixelMap> secondResult =
        ResourceManagerUtils::GetPixelMapByName("second_refresh_nonexistent");

    // Then: 不存在的资源名返回空指针
    EXPECT_EQ(secondResult, nullptr);
    EXPECT_NE(ResourceManagerUtils::resourceManager_, nullptr);

    DTEST_LOG << "ResourceManagerUtilsTest GetPixelMapByName_003 end" << std::endl;
}

/**
 * @tc.name: GetSystemStringByName_004
 * @tc.desc: 测试多次调用GetSystemStringByName后resConfig_已存在的场景（覆盖34行false分支）
 *           resConfig_在首次调用时创建，后续调用时跳过创建
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetSystemStringByName_004, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_004 begin" << std::endl;

    // Given: 重置静态状态
    ResourceManagerUtils::resourceManager_ = nullptr;
    ResourceManagerUtils::resConfig_ = nullptr;

    // 第一次调用创建resConfig_
    (void)ResourceManagerUtils::GetSystemStringByName("create_resconfig");

    if (ResourceManagerUtils::resConfig_ == nullptr) {
        GTEST_SKIP() << "CreateResConfig returned null, cannot test resConfig_ exists path";
    }

    // When: 第二次调用，resConfig_已存在（覆盖34行false分支），InitResourceManager跳过resConfig_创建
    // resourceManager_也非空时，跳过创建直接进入RefreshResConfig
    std::string result = ResourceManagerUtils::GetSystemStringByName("resconfig_already_exists");

    // Then: 不崩溃，返回空字符串
    EXPECT_TRUE(result.empty());
    // resConfig_仍然非空
    EXPECT_NE(ResourceManagerUtils::resConfig_, nullptr);

    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_004 end" << std::endl;
}

/**
 * @tc.name: GetSystemStringByName_005
 * @tc.desc: 测试RefreshResConfig正常执行路径（覆盖55行false、61行false、65行false、70行false分支）
 *           通过两次调用确保第二次进入RefreshResConfig，验证系统语言非空、forLanguageTag成功、
 *           resConfig_非空、resourceManager_非空的完整路径
 * @tc.type: FUNC
 */
HWTEST_F(ResourceManagerUtilsTest, GetSystemStringByName_005, TestSize.Level3)
{
    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_005 begin" << std::endl;

    // Given: 重置静态状态，首次调用初始化
    ResourceManagerUtils::resourceManager_ = nullptr;
    ResourceManagerUtils::resConfig_ = nullptr;
    (void)ResourceManagerUtils::GetSystemStringByName("init_for_refresh");

    if (ResourceManagerUtils::resourceManager_ == nullptr || ResourceManagerUtils::resConfig_ == nullptr) {
        GTEST_SKIP() << "Init failed, cannot test RefreshResConfig normal path";
    }

    // When: 第二次调用，resourceManager_和resConfig_均非空，
    // InitResourceManager跳过创建，直接调用RefreshResConfig：
    // - language非空（55行false分支）
    // - forLanguageTag成功（61行false分支）
    // - resConfig_非空（65行false分支）
    // - resourceManager_非空（70行false分支）
    // - UpdateResConfig被调用
    std::string result = ResourceManagerUtils::GetSystemStringByName("trigger_refresh_resconfig");

    // Then: 不崩溃，返回空字符串（资源名不存在）
    EXPECT_TRUE(result.empty());
    // 调用后resourceManager_和resConfig_仍非空
    EXPECT_NE(ResourceManagerUtils::resourceManager_, nullptr);
    EXPECT_NE(ResourceManagerUtils::resConfig_, nullptr);

    DTEST_LOG << "ResourceManagerUtilsTest GetSystemStringByName_005 end" << std::endl;
}

} // namespace OHOS