/**
 * @file BasicInterfaces.ino
 * @brief LoRaMeshSDK smoke test – packet, frame, scheduler, heartbeat, application.
 *
 * Arduino IDE : File → Examples → LoRaMeshSDK → BasicInterfaces
 * PlatformIO  : cd examples/BasicInterfaces && pio run -t upload
 */

#include <Arduino.h>

#include <loramesh/application/ApplicationBase.h>
#include <loramesh/application/HeartbeatService.h>
#include <loramesh/application/Scheduler.h>
#include <loramesh/frame/FrameEncoder.h>
#include <loramesh/packet/Packet.h>
#include <loramesh/utils/BuildInfo.h>

using namespace LoRaMesh;
using namespace LoRaMesh::Frame;
using TransportFrame = LoRaMesh::Frame::Frame;

class SerialApp final : public ApplicationBase
{
public:

    SerialApp() : ApplicationBase("BasicInterfaces") {}

protected:

    Result<void> onStart() noexcept override
    {
        Serial.println(F("[app] started"));
        return {};
    }
};

class LogTask final : public ITask
{
public:

    void execute(std::uint32_t now) noexcept override
    {
        Serial.printf("[task] tick %u ms\n", now);
    }
};

SerialApp g_app;
Scheduler<4> g_scheduler;
HeartbeatService g_heartbeat(2000U);
LogTask g_logTask;

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println(F("\n=== LoRaMeshSDK BasicInterfaces ==="));

    const auto& info = GetBuildInfo();
    Serial.printf(
        "SDK v%u.%u.%u\n",
        info.sdkVersion.major,
        info.sdkVersion.minor,
        info.sdkVersion.patch);

    FrameEncoder encoder;
    TransportFrame frame{};
    const char payload[] = "esp32-ok";

    if (encoder.encode(
            reinterpret_cast<const std::uint8_t*>(payload),
            sizeof(payload) - 1U,
            FrameType::Data,
            0U,
            frame))
    {
        Serial.printf("[frame] payload bytes: %u\n",
                      static_cast<unsigned>(frame.payloadSize));
    }
    else
    {
        Serial.println(F("[frame] encode FAILED"));
    }

    Packet<64> packet;
    if (packet.append(
            reinterpret_cast<const std::uint8_t*>(payload),
            sizeof(payload) - 1U))
    {
        Serial.printf("[packet] size: %u\n", static_cast<unsigned>(packet.size()));
    }

    ScheduledTask entry{};
    entry.id = 1;
    entry.name = "logger";
    entry.task = &g_logTask;
    entry.interval = 3000U;
    (void)g_scheduler.addTask(entry);

    (void)g_heartbeat.start();
    (void)g_app.initialize();
    (void)g_app.start();

    Serial.println(F("Setup complete."));
}

void loop()
{
    const std::uint32_t now = millis();
    g_app.update(now);
    g_scheduler.update(now);
    g_heartbeat.update(now);
    delay(10);
}
