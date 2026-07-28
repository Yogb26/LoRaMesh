#pragma once

/**
 * Shared helpers for PlatformIO Unity tests (ESP32 + native).
 */

#ifdef ARDUINO
#include <Arduino.h>
#endif

#include <unity.h>

#include <cstring>

#define LM_TEST_ASSERT_TRUE(expr) TEST_ASSERT_TRUE(expr)
#define LM_TEST_ASSERT_FALSE(expr) TEST_ASSERT_FALSE(expr)
#define LM_TEST_ASSERT_EQUAL(expected, actual) TEST_ASSERT_EQUAL(expected, actual)
#define LM_TEST_ASSERT_EQUAL_UINT32(expected, actual) TEST_ASSERT_EQUAL_UINT32(expected, actual)
#define LM_TEST_ASSERT_EQUAL_INT(expected, actual) TEST_ASSERT_EQUAL_INT(expected, actual)
#define LM_TEST_ASSERT_EQUAL_MEMORY(expected, actual, len) \
    TEST_ASSERT_EQUAL_MEMORY(expected, actual, len)
