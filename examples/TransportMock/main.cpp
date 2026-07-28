// PlatformIO entry point (Arduino IDE uses TransportMock.ino)

#include <Arduino.h>
#include <loramesh/packet/Packet.h>
#include <examples/common/MockTransport.h>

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

    if (!g_transport.initialize(config) || !g_transport.start())
    {
        Serial.println(F("[FAIL] transport init"));
        return;
    }

    Packet<64> packet;
    const uint8_t data[] = {0x01, 0x02, 0x03, 0x04};
    (void)packet.append(data, sizeof(data));

    if (!g_transport.transmit(PacketView(packet)))
    {
        Serial.println(F("[FAIL] transmit"));
        return;
    }

    Serial.printf("[transport] tx=%u size=%u\n",
                  static_cast<unsigned>(g_transport.txCount()),
                  static_cast<unsigned>(g_transport.lastTxSize()));
    Serial.println(F("[PASS] ITransport mock OK"));
}

void loop() {}
