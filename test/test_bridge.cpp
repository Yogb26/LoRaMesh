#include <unity.h>
#include <cstring>

#include "../loramesh/base/DeviceID.h"
#include "../loramesh/base/MACAddress.h"
#include "../loramesh/base/UUID.h"
#include "../loramesh/config/JsonConfigParser.h"
#include "../examples/common/MockDataChannel.h"
#include "../loramesh/bridge/TransportBridge.h"

using namespace LoRaMesh;

static void test_device_id_parse()
{
    const auto result = DeviceID::parse("NRFM123456789789");
    TEST_ASSERT_TRUE(result.hasValue());
    TEST_ASSERT_EQUAL_STRING("NRFM123456789789", result.value().c_str());
}

static void test_mac_parse()
{
    const auto result = MACAddress::parse("AA:BB:CC:DD:EE:FF");
    TEST_ASSERT_TRUE(result.hasValue());
    TEST_ASSERT_EQUAL_HEX8(0xAA, result.value()[0]);
    TEST_ASSERT_EQUAL_HEX8(0xFF, result.value()[5]);
}

static void test_uuid_parse()
{
    const auto result = UUID::parse("550e8400-e29b-41d4-a716-446655440000");
    TEST_ASSERT_TRUE(result.hasValue());
}

static void test_json_config_parse()
{
    const char* json =
        "{\"DeviceID\":\"NRFM123456789789\","
        "\"UUID\":\"550e8400-e29b-41d4-a716-446655440000\","
        "\"MACAddress\":\"AA:BB:CC:DD:EE:FF\","
        "\"BridgeBleToE22\":true,"
        "\"BridgeE22ToEspNow\":true}";

    const auto result = JsonConfigParser::parse(json);
    TEST_ASSERT_TRUE(result.hasValue());
    TEST_ASSERT_TRUE(result.value().bridge.bleToE22);
    TEST_ASSERT_TRUE(result.value().bridge.e22ToEspNow);
}

static void test_bridge_ble_to_e22_to_espnow()
{
    MockDataChannel ble(BridgeHop::BLE);
    MockDataChannel tcp(BridgeHop::TCP, false);
    MockDataChannel e22(BridgeHop::E22);
    MockDataChannel espNow(BridgeHop::ESPNow);

    ble.start();
    e22.start();
    espNow.start();

    DeviceConfig config{};
    config.bridge.bleToE22 = true;
    config.bridge.e22ToEspNow = true;

    TransportBridge bridge(ble, tcp, e22, espNow);
    bridge.applyConfig(config);
    bridge.start();

    BridgePacket blePacket{};
    blePacket.source = BridgeHop::BLE;
    const char payload[] = "payload";
    blePacket.length = 7U;
    std::memcpy(blePacket.payload.data(), payload, blePacket.length);
    ble.injectRx(blePacket);

    bridge.poll();
    TEST_ASSERT_TRUE(e22.hasTx());

    BridgePacket e22Forwarded = e22.popTx();
    e22Forwarded.source = BridgeHop::E22;
    e22.injectRx(e22Forwarded);

    bridge.poll();
    TEST_ASSERT_TRUE(espNow.hasTx());
    TEST_ASSERT_GREATER_OR_EQUAL(1U, bridge.forwardedCount());
}

void run_bridge_tests()
{
    RUN_TEST(test_device_id_parse);
    RUN_TEST(test_mac_parse);
    RUN_TEST(test_uuid_parse);
    RUN_TEST(test_json_config_parse);
    RUN_TEST(test_bridge_ble_to_e22_to_espnow);
}
