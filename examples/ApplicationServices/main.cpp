// PlatformIO entry point (Arduino IDE uses ApplicationServices.ino)

#include <Arduino.h>
#include <loramesh/application/CommandRegistry.h>
#include <loramesh/application/HeartbeatService.h>
#include <loramesh/application/MessageDispatcher.h>
#include <loramesh/application/Scheduler.h>
#include <loramesh/application/ServiceLocator.h>

using namespace LoRaMesh;

class PingCommand final : public ICommandHandler {
public:
    Result<void> execute(CommandContext&) noexcept override {
        Serial.println(F("[cmd] ping executed"));
        return {};
    }
};

class StatusHandler final : public IMessageHandler {
public:
    void handleMessage(const Message& msg) noexcept override {
        Serial.printf("[msg] id=%u received\n", msg.id);
    }
};

class ServiceTask final : public ITask {
public:
    void execute(std::uint32_t) noexcept override {
        Serial.println(F("[task] service tick"));
    }
};

Scheduler<4> g_scheduler;
MessageDispatcher<4, 8> g_dispatcher;
CommandRegistry<4> g_commands;
ServiceLocator<4> g_locator;
HeartbeatService g_heartbeat(1500U);
PingCommand g_ping;
StatusHandler g_statusHandler;
ServiceTask g_serviceTask;

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println(F("\n=== LoRaMeshSDK ApplicationServices ==="));

    (void)g_dispatcher.subscribe(100, g_statusHandler);

    CommandEntry pingEntry{};
    pingEntry.id = 1;
    pingEntry.name = "ping";
    pingEntry.handler = &g_ping;
    (void)g_commands.registerCommand(pingEntry);
    (void)g_locator.registerService(10, "heartbeat", g_heartbeat);

    ScheduledTask task{};
    task.id = 1;
    task.name = "service";
    task.task = &g_serviceTask;
    task.interval = 4000U;
    (void)g_scheduler.addTask(task);
    (void)g_heartbeat.start();

    Message msg{};
    msg.id = 100;
    (void)g_dispatcher.publish(msg);
    g_dispatcher.process();

    CommandContext ctx{};
    (void)g_commands.execute(1, ctx);
    Serial.println(F("Services initialized."));
}

void loop()
{
    g_scheduler.update(millis());
    g_heartbeat.update(millis());
    delay(10);
}
