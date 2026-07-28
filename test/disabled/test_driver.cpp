#include "test_helpers.h"
#include "mocks/MockDriver.h"

using namespace LoRaMesh;
using namespace LoRaMesh::Test;

static void test_mock_driver_read_write()
{
    MockDriver driver;
    LM_TEST_ASSERT_TRUE(driver.initialize().hasValue());
    LM_TEST_ASSERT_TRUE(driver.start().hasValue());
    LM_TEST_ASSERT_TRUE(driver.ready());

    const std::uint8_t input[] = {0x10, 0x20, 0x30};
    driver.pushRx(input, 3U);

    std::uint8_t output[3] = {};
    const auto readResult = driver.read(output, 3U);
    LM_TEST_ASSERT_TRUE(readResult.hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(3U, readResult.value());
    LM_TEST_ASSERT_EQUAL_INT(0x10, output[0]);

    const auto writeResult = driver.write(input, 3U);
    LM_TEST_ASSERT_TRUE(writeResult.hasValue());
    LM_TEST_ASSERT_EQUAL_UINT32(3U, driver.txSize());
}

void run_driver_tests()
{
    RUN_TEST(test_mock_driver_read_write);
}
