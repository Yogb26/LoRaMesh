#include <Arduino.h>
#include <cstring>

#include "../../loramesh/config/DeviceConfig.h"
#include "../../loramesh/config/JsonConfigParser.h"
#include "../../loramesh/bridge/TransportBridge.h"

#if defined(LORAMESH_BRIDGE_SIM)
#include "../common/MockDataChannel.h"
#else
#include "../../loramesh/esp32/channels/BLEConfigChannel.h"
#include "../../loramesh/esp32/channels/TCPConfigChannel.h"
#include "../../loramesh/esp32/channels/E22UartChannel.h"
#include "../../loramesh/esp32/channels/ESPNowChannel.h"
#endif

using namespace LoRaMesh;

namespace
{

constexpr char kDefaultConfigJson[] =
    "{"
    "\"DeviceID\":\"NRFM123456789789\","
    "\"UUID\":\"550e8400-e29b-41d4-a716-446655440000\","
    "\"MACAddress\":\"AA:BB:CC:DD:EE:FF\","
    "\"IPv4Address\":\"192.168.1.100\","
    "\"IPv6Address\":\"fe80::1\","
    "\"BLEEnabled\":true,"
    "\"BLEDeviceName\":\"LoRaMesh-GW\","
    "\"TCPEnabled\":false,"
    "\"TCPHost\":\"192.168.1.1\","
    "\"TCPPort\":8080,"
    "\"E22Enabled\":true,"
    "\"E22Address\":1,"
    "\"E22Channel\":23,"
    "\"E22BaudRate\":9600,"
    "\"ESPNowEnabled\":true,"
    "\"ESPNowPeerMAC\":\"FF:FF:FF:FF:FF:FF\","
    "\"ESPNowChannel\":1,"
    "\"BridgeBleToE22\":true,"
    "\"BridgeE22ToEspNow\":true"
    "}";

DeviceConfig g_config{};
TransportBridge* g_bridge = nullptr;

#if defined(LORAMESH_BRIDGE_SIM)
MockDataChannel g_ble(BridgeHop::BLE);
MockDataChannel g_tcp(BridgeHop::TCP, false);
MockDataChannel g_e22(BridgeHop::E22);
MockDataChannel g_espNow(BridgeHop::ESPNow);
#else
BLEConfigChannel g_ble;
TCPConfigChannel g_tcp;
E22UartChannel g_e22(Serial2);
ESPNowChannel g_espNow;
#endif

void logConfig(const DeviceConfig& config)
{
    char json[512]{};
    if (JsonConfigParser::serialize(config, json, sizeof(json)))
    {
        Serial.println(json);
    }
}

void runSimulationTick()
{
#if defined(LORAMESH_BRIDGE_SIM)
    static bool injected = false;
    if (!injected)
    {
        BridgePacket blePacket{};
        blePacket.source = BridgeHop::BLE;
        const char payload[] = "hello-from-ble";
        blePacket.length = std::strlen(payload);
        std::memcpy(blePacket.payload.data(), payload, blePacket.length);
        g_ble.injectRx(blePacket);
        injected = true;
        Serial.println("[SIM] Injected BLE payload");
    }

    if (g_e22.hasTx())
    {
        const BridgePacket forwarded = g_e22.popTx();
        Serial.print("[SIM] E22 TX: ");
        Serial.write(forwarded.payload.data(), forwarded.length);
        Serial.println();

        BridgePacket e22Rx = forwarded;
        e22Rx.source = BridgeHop::E22;
        g_e22.injectRx(e22Rx);
    }

    if (g_espNow.hasTx())
    {
        const BridgePacket forwarded = g_espNow.popTx();
        Serial.print("[SIM] ESP-NOW TX: ");
        Serial.write(forwarded.payload.data(), forwarded.length);
        Serial.println();
    }
#endif
}

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println();
    Serial.println("LoRaMesh V4 BLE -> E22 -> ESP-NOW bridge");

    const auto parsed = JsonConfigParser::parse(kDefaultConfigJson);
    if (!parsed)
    {
        Serial.println("Failed to parse default config");
        return;
    }

    g_config = parsed.value();
    logConfig(g_config);

#if !defined(LORAMESH_BRIDGE_SIM)
    g_ble.configure(g_config.ble);
    g_tcp.configure(g_config.tcp);
    g_e22.configure(g_config.e22);
    g_espNow.configure(g_config.espNow);
#endif

    static TransportBridge bridge(g_ble, g_tcp, g_e22, g_espNow);
    g_bridge = &bridge;
    g_bridge->applyConfig(g_config);

    if (!g_bridge->start())
    {
        Serial.println("Bridge start failed");
        return;
    }

    Serial.println("Bridge started. Send CONFIG:{...json...} on BLE/TCP to update settings.");
}

void loop()
{
    if (g_bridge == nullptr)
    {
        return;
    }

    runSimulationTick();
    g_bridge->poll();
    delay(10);
}
