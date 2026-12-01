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
#include <memory>
#include <securec.h>
#include <cstdint>

#include "mcsubscriptioncenterone_fuzzer.h"
#include "mc_subscription_center.h"
#include "mc_event_listener.h"
#include "mc_command_base.h"
#include "mc_data_buffer.h"
#include "mechbody_controller_log.h"
#include "mechbody_controller_enums.h"

using namespace OHOS::MechBodyController;

namespace {
    const std::string TAG = "McSubscriptionCenterOneFuzzTest";
}

class MockMechEventListener : public IMechEventListener {
public:
    MockMechEventListener() = default;
    ~MockMechEventListener() override = default;

    void MechAttitudeNotify(const std::shared_ptr<CommonRegisterMechPositionInfoCmd> &cmd) override {}
    void MechButtonEventNotify(const std::shared_ptr<CommonRegisterMechKeyEventCmd> &cmd) override {}
    void MechParamNotify(const std::shared_ptr<CommonRegisterMechStateInfoCmd> &cmd) override {}
    void MechGenericEventNotify(const std::shared_ptr<NormalRegisterMechGenericEventCmd>& cmd) override {}
    void MechCliffInfoNotify(const std::shared_ptr<RegisterMechCliffInfoCmd>& cmd) override {}
    void MechObstacleInfoNotify(const std::shared_ptr<RegisterMechObstacleInfoCmd>& cmd) override {}
    void MechExecutionResultNotify(const std::shared_ptr<RegisterMechControlResultCmd> &cmd) override {}
    void MechWheelZoomNotify(const std::shared_ptr<RegisterMechWheelDataCmd> &cmd) override {}
    void MechTrackingStatusNotify(const std::shared_ptr<CommonRegisterMechTrackingEnableCmd> &cmd) override {}
};

class MockCommandBase : public CommandBase {
public:
    MockCommandBase() = default;
    ~MockCommandBase() override = default;

    std::shared_ptr<MechDataBuffer> Marshal() const override
    {
        return nullptr;
    }

    void TriggerResponse(std::shared_ptr<MechDataBuffer> data) override {}

    void SetCmdSet(uint8_t cmdSet) { cmdSet_ = cmdSet; }
    void SetCmdId(uint8_t cmdId) { cmdId_ = cmdId; }
};

static void TestSubscribe(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    bool shouldBeNull = provider.ConsumeBool();
    std::shared_ptr<IMechEventListener> listener = nullptr;

    if (!shouldBeNull) {
        listener = std::make_shared<MockMechEventListener>();
    }

    uint16_t type = provider.ConsumeIntegral<uint16_t>();
    subscriptionCenter.Subscribe(type, listener);
}

static void TestUnSubscribe(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    bool shouldBeNull = provider.ConsumeBool();
    std::shared_ptr<IMechEventListener> listener = nullptr;

    if (!shouldBeNull) {
        listener = std::make_shared<MockMechEventListener>();
    }

    uint16_t type = provider.ConsumeIntegral<uint16_t>();
    subscriptionCenter.UnSubscribe(type, listener);
}

static void TestNotify(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    bool shouldBeNull = provider.ConsumeBool();
    std::shared_ptr<CommandBase> cmd = nullptr;

    if (!shouldBeNull) {
        cmd = std::make_shared<MockCommandBase>();
        if (cmd != nullptr) {
            auto mockCmd = std::static_pointer_cast<MockCommandBase>(cmd);
            mockCmd->SetCmdSet(provider.ConsumeIntegral<uint8_t>());
            mockCmd->SetCmdId(provider.ConsumeIntegral<uint8_t>());
        }
    }

    subscriptionCenter.Notify(cmd);
}

static void TestNotifyWithSubscription(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    auto listener = std::make_shared<MockMechEventListener>();
    if (listener == nullptr) {
        return;
    }

    bool testNullCmd = provider.ConsumeBool();
    if (testNullCmd) {
        subscriptionCenter.Subscribe(CMD_TYPE_BUTTON_EVENT_NOTIFY, listener);
        subscriptionCenter.Notify(nullptr);
        return;
    }

    bool testNoSubscriber = provider.ConsumeBool();
    if (testNoSubscriber) {
        auto cmd = std::make_shared<MockCommandBase>();
        if (cmd != nullptr) {
            auto mockCmd = std::static_pointer_cast<MockCommandBase>(cmd);
            mockCmd->SetCmdSet(0x02);
            mockCmd->SetCmdId(0x40);
        }
        subscriptionCenter.Notify(cmd);
        return;
    }

    uint16_t cmdType = provider.ConsumeIntegral<uint16_t>();
    subscriptionCenter.Subscribe(cmdType, listener);

    auto cmd = std::make_shared<MockCommandBase>();
    if (cmd != nullptr) {
        auto mockCmd = std::static_pointer_cast<MockCommandBase>(cmd);
        uint8_t cmdSet = static_cast<uint8_t>((cmdType >> 8) & 0xFF);
        uint8_t cmdId = static_cast<uint8_t>(cmdType & 0xFF);
        mockCmd->SetCmdSet(cmdSet);
        mockCmd->SetCmdId(cmdId);
    }
    subscriptionCenter.Notify(cmd);
}

static void TestNotifyButtonEvent(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    auto listener = std::make_shared<MockMechEventListener>();
    if (listener == nullptr) {
        return;
    }

    subscriptionCenter.Subscribe(CMD_TYPE_BUTTON_EVENT_NOTIFY, listener);

    bool testNullCmd = provider.ConsumeBool();
    if (testNullCmd) {
        subscriptionCenter.Notify(nullptr);
        return;
    }

    auto cmd = std::make_shared<MockCommandBase>();
    if (cmd != nullptr) {
        auto mockCmd = std::static_pointer_cast<MockCommandBase>(cmd);
        mockCmd->SetCmdSet(0x02);
        mockCmd->SetCmdId(0x40);
    }
    subscriptionCenter.Notify(cmd);
}

static void TestNotifyParam(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    auto listener = std::make_shared<MockMechEventListener>();
    if (listener == nullptr) {
        return;
    }

    subscriptionCenter.Subscribe(CMD_TYPE_PARAM_NOTIFY, listener);

    bool testNullCmd = provider.ConsumeBool();
    if (testNullCmd) {
        subscriptionCenter.Notify(nullptr);
        return;
    }

    auto cmd = std::make_shared<MockCommandBase>();
    if (cmd != nullptr) {
        auto mockCmd = std::static_pointer_cast<MockCommandBase>(cmd);
        mockCmd->SetCmdSet(0x02);
        mockCmd->SetCmdId(0x41);
    }
    subscriptionCenter.Notify(cmd);
}

static void TestNotifyAttitude(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    auto listener = std::make_shared<MockMechEventListener>();
    if (listener == nullptr) {
        return;
    }

    subscriptionCenter.Subscribe(CMD_TYPE_ATTITUDE_NOTIFY, listener);

    bool testNullCmd = provider.ConsumeBool();
    if (testNullCmd) {
        subscriptionCenter.Notify(nullptr);
        return;
    }

    auto cmd = std::make_shared<MockCommandBase>();
    if (cmd != nullptr) {
        auto mockCmd = std::static_pointer_cast<MockCommandBase>(cmd);
        mockCmd->SetCmdSet(0x02);
        mockCmd->SetCmdId(0x42);
    }
    subscriptionCenter.Notify(cmd);
}

static void TestNotifyExeResult(FuzzedDataProvider &provider)
{
    SubscriptionCenter &subscriptionCenter = SubscriptionCenter::GetInstance();

    auto listener = std::make_shared<MockMechEventListener>();
    if (listener == nullptr) {
        return;
    }

    subscriptionCenter.Subscribe(CMD_TYPE_EXE_RESULT_NOTIFY, listener);

    bool testNullCmd = provider.ConsumeBool();
    if (testNullCmd) {
        subscriptionCenter.Notify(nullptr);
        return;
    }

    auto cmd = std::make_shared<MockCommandBase>();
    if (cmd != nullptr) {
        auto mockCmd = std::static_pointer_cast<MockCommandBase>(cmd);
        mockCmd->SetCmdSet(0x02);
        mockCmd->SetCmdId(0x43);
    }
    subscriptionCenter.Notify(cmd);
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    FuzzedDataProvider provider(data, size);
    TestSubscribe(provider);
    TestUnSubscribe(provider);
    TestNotify(provider);
    TestNotifyWithSubscription(provider);
    TestNotifyButtonEvent(provider);
    TestNotifyParam(provider);
    TestNotifyAttitude(provider);
    TestNotifyExeResult(provider);
    return 0;
}