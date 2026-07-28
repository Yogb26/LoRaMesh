#include "test_helpers.h"

#include <loramesh/base/FixedQueue.h>
#include <loramesh/base/FixedVector.h>
#include <loramesh/frame/FrameDecoder.h>
#include <loramesh/frame/FrameEncoder.h>
#include <loramesh/packet/Packet.h>

#include <array>
#include <cstring>

using namespace LoRaMesh;
using namespace LoRaMesh::Frame;
using TransportFrame = LoRaMesh::Frame::Frame;

static void test_fixed_vector_push_and_erase()
{
    FixedVector<int, 4> values;
    LM_TEST_ASSERT_TRUE(values.empty());
    LM_TEST_ASSERT_TRUE(values.push_back(1));
    LM_TEST_ASSERT_TRUE(values.push_back(2));
    LM_TEST_ASSERT_EQUAL_UINT32(2U, values.size());
    LM_TEST_ASSERT_TRUE(values.erase(0));
    LM_TEST_ASSERT_EQUAL_INT(2, values[0]);
}

static void test_fixed_queue_fifo()
{
    FixedQueue<int, 2> queue;
    LM_TEST_ASSERT_TRUE(queue.push(10));
    LM_TEST_ASSERT_TRUE(queue.push(20));
    LM_TEST_ASSERT_TRUE(queue.full());

    int value = 0;
    LM_TEST_ASSERT_TRUE(queue.pop(value));
    LM_TEST_ASSERT_EQUAL_INT(10, value);
    LM_TEST_ASSERT_TRUE(queue.pop(value));
    LM_TEST_ASSERT_EQUAL_INT(20, value);
}

static void test_frame_encoder_sets_payload()
{
    FrameEncoder encoder;
    TransportFrame frame{};

    const char payload[] = "hello-mesh";
    const auto encoded = encoder.encode(
        reinterpret_cast<const std::uint8_t*>(payload),
        sizeof(payload) - 1U,
        FrameType::Data,
        0U,
        frame);

    LM_TEST_ASSERT_TRUE(encoded.hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(TransportFrame::SOF, frame.header.startOfFrame);
    LM_TEST_ASSERT_EQUAL_UINT32(sizeof(payload) - 1U, frame.payloadSize);
    LM_TEST_ASSERT_EQUAL_MEMORY(
        payload,
        frame.payload.data(),
        frame.payloadSize);
}

static void test_frame_decode_validates_header()
{
    FrameEncoder encoder;
    FrameDecoder decoder;
    TransportFrame encoded{};
    TransportFrame decoded{};

    const char payload[] = "mesh";
    LM_TEST_ASSERT_TRUE(encoder.encode(
        reinterpret_cast<const std::uint8_t*>(payload),
        sizeof(payload) - 1U,
        FrameType::Data,
        0U,
        encoded).hasValue());

    std::array<std::uint8_t, MaxFrameSize> raw{};
    const std::size_t rawSize = encoded.header.length;

    std::memcpy(raw.data(), &encoded.header, sizeof(encoded.header));
    std::memcpy(
        raw.data() + HeaderSize,
        encoded.payload.data(),
        encoded.payloadSize);
    std::memcpy(
        raw.data() + HeaderSize + encoded.payloadSize,
        &encoded.crc,
        sizeof(encoded.crc));

    LM_TEST_ASSERT_TRUE(decoder.decode(raw.data(), rawSize, decoded).hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(encoded.payloadSize, decoded.payloadSize);
}

static void test_packet_append_and_clear()
{
    Packet<64> packet;
    LM_TEST_ASSERT_TRUE(packet.empty());

    const std::uint8_t bytes[] = {0x01, 0x02, 0x03};
    const auto appendResult = packet.append(bytes, 3U);
    LM_TEST_ASSERT_TRUE(appendResult.hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(3U, packet.size());

    packet.clear();
    LM_TEST_ASSERT_TRUE(packet.empty());
}

void run_core_tests()
{
    RUN_TEST(test_fixed_vector_push_and_erase);
    RUN_TEST(test_fixed_queue_fifo);
    RUN_TEST(test_frame_encoder_sets_payload);
    RUN_TEST(test_frame_decode_validates_header);
    RUN_TEST(test_packet_append_and_clear);
}
