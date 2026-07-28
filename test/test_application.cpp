#include "test_helpers.h"

#include <loramesh/application/ApplicationBase.h>
#include <loramesh/application/ApplicationManager.h>
#include <loramesh/application/CommandRegistry.h>
#include <loramesh/application/HeartbeatService.h>
#include <loramesh/application/MessageDispatcher.h>
#include <loramesh/application/Scheduler.h>
#include <loramesh/application/ServiceLocator.h>

using namespace LoRaMesh;

namespace
{

class EchoCommand final : public ICommandHandler
{
public:

    Result<void> execute(CommandContext& context) noexcept override
    {
        executed = true;
        (void)context;
        return {};
    }

    bool executed = false;
};

class CountingTask final : public ITask
{
public:

    explicit CountingTask(int& counter) : m_counter(counter) {}

    void execute(std::uint32_t) noexcept override
    {
        ++m_counter;
    }

private:

    int& m_counter;
};

class HeartbeatListener final : public IHeartbeatListener
{
public:

    void onHeartbeat(const HeartbeatInfo& info) noexcept override
    {
        lastSequence = info.sequence;
    }

    std::uint32_t lastSequence = 0U;
};

class DemoApplication final : public ApplicationBase
{
public:

    DemoApplication() : ApplicationBase("DemoApp") {}

    bool initialized = false;
    bool started = false;

protected:

    Result<void> onInitialize() noexcept override
    {
        initialized = true;
        return {};
    }

    Result<void> onStart() noexcept override
    {
        started = true;
        return {};
    }
};

class MessageSink final : public IMessageHandler
{
public:

    void handleMessage(const Message& message) noexcept override
    {
        receivedId = message.id;
    }

    MessageId receivedId = InvalidMessageId;
};

} // namespace

static void test_scheduler_runs_periodic_task()
{
    int counter = 0;
    CountingTask task(counter);

    Scheduler<4> scheduler;
    ScheduledTask entry{};
    entry.id = 1;
    entry.name = "counter";
    entry.task = &task;
    entry.interval = 100U;
    entry.lastRun = 0U;

    LM_TEST_ASSERT_TRUE(scheduler.addTask(entry).hasValue());
    scheduler.update(200U);
    LM_TEST_ASSERT_EQUAL_INT(1, counter);
}

static void test_message_dispatcher_routes_messages()
{
    MessageDispatcher<4, 4> dispatcher;
    MessageSink sink;

    LM_TEST_ASSERT_TRUE(dispatcher.subscribe(42, sink).hasValue());

    Message message{};
    message.id = 42;
    LM_TEST_ASSERT_TRUE(dispatcher.publish(message).hasValue());
    dispatcher.process();

    LM_TEST_ASSERT_EQUAL_UINT32(42U, sink.receivedId);
}

static void test_command_registry_executes_handler()
{
    CommandRegistry<4> registry;
    EchoCommand command;

    CommandEntry entry{};
    entry.id = 7;
    entry.name = "echo";
    entry.handler = &command;

    LM_TEST_ASSERT_TRUE(registry.registerCommand(entry).hasValue());

    CommandContext context{};
    LM_TEST_ASSERT_TRUE(registry.execute(7, context).hasValue());
    LM_TEST_ASSERT_TRUE(command.executed);
}

static void test_service_locator_finds_service()
{
    ServiceLocator<4> locator;
    HeartbeatService service;

    LM_TEST_ASSERT_TRUE(locator.registerService(1, "heartbeat", service).hasValue());

    const auto found = locator.find<HeartbeatService>(1);
    LM_TEST_ASSERT_TRUE(found.hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(service.interval(), found.value()->interval());
}

static void test_application_manager_lifecycle()
{
    ApplicationManager<2> manager;
    DemoApplication app;

    LM_TEST_ASSERT_TRUE(manager.registerApplication(app).hasValue());
    LM_TEST_ASSERT_TRUE(manager.initialize().hasValue());
    LM_TEST_ASSERT_TRUE(app.initialized);
    LM_TEST_ASSERT_TRUE(manager.start().hasValue());
    LM_TEST_ASSERT_TRUE(app.started);
    LM_TEST_ASSERT_TRUE(app.running());
    manager.update(1000U);
    LM_TEST_ASSERT_TRUE(manager.stop().hasValue());
}

static void test_heartbeat_service_notifies_listener()
{
    HeartbeatService service(100U);
    HeartbeatListener listener;
    service.setListener(&listener);

    LM_TEST_ASSERT_TRUE(service.start().hasValue());
    service.update(150U);

    LM_TEST_ASSERT_EQUAL_UINT32(1U, listener.lastSequence);
}

void run_application_tests()
{
    RUN_TEST(test_scheduler_runs_periodic_task);
    RUN_TEST(test_message_dispatcher_routes_messages);
    RUN_TEST(test_command_registry_executes_handler);
    RUN_TEST(test_service_locator_finds_service);
    RUN_TEST(test_application_manager_lifecycle);
    RUN_TEST(test_heartbeat_service_notifies_listener);
}
