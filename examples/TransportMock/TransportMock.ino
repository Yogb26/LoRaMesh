/**
 * @file TransportMock.ino
 * @brief Test ITransport lifecycle and transmit using an in-memory mock.
 *
 * Arduino IDE : File → Examples → LoRaMeshSDK → TransportMock
 * PlatformIO  : pio run -e example_transport -t upload && pio device monitor
 */

#include <Arduino.h>

#include <loramesh/packet/Packet.h>

#include "../common/MockTransport.h"

using namespace LoRaMesh;

MockTransport g_transport;

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println(F("\n=== LoRaMeshSDK TransportMock ==="));

    TransportConfig config{};
    config.maximumPacketSize = 128;
    config.maximumPayloadSize = 120;
    config.queue.transmitQueueSize = 4;
    config.queue.receiveQueueSize = 4;

    if (!g_transport.initialize(config))
    {
        Serial.println(F("[FAIL] initialize"));
        return;
    }

    if (!g_transport.start())
    {
        Serial.println(F("[FAIL] start"));
        return;
    }

    Serial.printf("[transport] name=%s type=%u ready=%d\n",
                  g_transport.name(),
                  static_cast<unsigned>(g_transport.type()),
                  g_transport.ready() ? 1 : 0);

    Packet<64> packet;
    const uint8_t data[] = {0x01, 0x02, 0x03, 0x04};
    packet.append(data, sizeof(data));

    if (!g_transport.transmit(PacketView(packet)))
    {
        Serial.println(F("[FAIL] transmit"));
        return;
    }

    Serial.printf("[transport] tx count=%u last size=%u\n",
                  static_cast<unsigned>(g_transport.txCount()),
                  static_cast<unsigned>(g_transport.lastTxSize()));
    Serial.println(F("[PASS] ITransport mock OK"));
}

void loop() {}
