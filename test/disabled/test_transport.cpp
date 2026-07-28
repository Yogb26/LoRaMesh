#include "test_helpers.h"
#include "mocks/MockTransport.h"

#include <loramesh/packet/Packet.h>

#include <cstring>

using namespace LoRaMesh;
using namespace LoRaMesh::Test;

static void test_mock_transport_lifecycle()
{
    MockTransport transport;
    TransportConfig config{};
    config.maximumPacketSize = 128;
    config.maximumPayloadSize = 120;
    config.queue.transmitQueueSize = 4;
    config.queue.receiveQueueSize = 4;

    LM_TEST_ASSERT_TRUE(transport.initialize(config).hasValue());
    LM_TEST_ASSERT_TRUE(transport.start().hasValue());
    LM_TEST_ASSERT_TRUE(transport.ready());
    LM_TEST_ASSERT_TRUE(transport.connected());
    LM_TEST_ASSERT_EQUAL(TransportType::Custom, transport.type());
    LM_TEST_ASSERT_TRUE(transport.supports(TransportCapability::Tx));
    LM_TEST_ASSERT_TRUE(transport.stop().hasValue());
}

static void test_mock_transport_transmit()
{
    MockTransport transport;
    TransportConfig config{};
    config.maximumPacketSize = 128;
    config.maximumPayloadSize = 120;
    config.queue.transmitQueueSize = 4;
    config.queue.receiveQueueSize = 4;

    LM_TEST_ASSERT_TRUE(transport.initialize(config).hasValue());
    LM_TEST_ASSERT_TRUE(transport.start().hasValue());

    Packet<64> packet;
    const std::uint8_t payload[] = {0xDE, 0xAD, 0xBE, 0xEF};
    LM_TEST_ASSERT_TRUE(packet.append(payload, 4U).hasValue());

    PacketView view(packet);
    LM_TEST_ASSERT_TRUE(transport.transmit(view).hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(1U, transport.txCount());
}

static void test_mock_transport_capabilities()
{
    MockTransport transport;
    LM_TEST_ASSERT_TRUE(transport.supportsBroadcast());
    LM_TEST_ASSERT_EQUAL_INT(0, std::strcmp(transport.name(), "MockTransport"));
}

void run_transport_tests()
{
    RUN_TEST(test_mock_transport_lifecycle);
    RUN_TEST(test_mock_transport_transmit);
    RUN_TEST(test_mock_transport_capabilities);
}
