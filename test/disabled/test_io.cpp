#include "test_helpers.h"
#include "mocks/MockByteChannel.h"

using namespace LoRaMesh;
using namespace LoRaMesh::Test;

static void test_mock_byte_channel_read_write()
{
    MockByteChannel channel;
    LM_TEST_ASSERT_TRUE(channel.open().hasValue());
    LM_TEST_ASSERT_TRUE(channel.isOpen());

    const std::uint8_t input[] = {'A', 'B', 'C'};
    channel.pushRx(input, 3U);

    std::uint8_t buffer[3] = {};
    ByteSpan span(buffer, 3U);
    const auto readResult = channel.read(span);
    LM_TEST_ASSERT_TRUE(readResult.hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(3U, readResult.value());

    ConstByteSpan out(input, 3U);
    const auto writeResult = channel.write(out);
    LM_TEST_ASSERT_TRUE(writeResult.hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(3U, channel.txSize());

    LM_TEST_ASSERT_TRUE(channel.close().hasValue());
}

void run_io_tests()
{
    RUN_TEST(test_mock_byte_channel_read_write);
}
