/**
 * PlatformIO Unity test runner (ESP32 Arduino + native host).
 *
 * Run on ESP32:  pio test -e esp32-test -vv
 * Run on host:   pio test -e native -vv
 */

#ifdef ARDUINO
#include <Arduino.h>
#endif

#include <unity.h>

// Test suites declared in separate translation units
extern void run_core_tests();
extern void run_application_tests();
extern void run_bridge_tests();
extern void run_transport_tests();
extern void run_driver_tests();
extern void run_io_tests();

#ifdef ARDUINO

void setup()
{
    Serial.begin(115200);

    unsigned long deadline = millis() + 3000UL;
    while (!Serial && millis() < deadline)
    {
        delay(10);
    }

    delay(200);
    Serial.println();
    Serial.println("LoRaMesh V4 Unity tests");
    Serial.println("=======================");

    UNITY_BEGIN();
    run_core_tests();
    run_application_tests();
    run_bridge_tests();
    UNITY_END();
}

void loop() {}

#else

int main(int, char**)
{
    UNITY_BEGIN();
    run_core_tests();
    run_application_tests();
    run_bridge_tests();
    UNITY_END();
}

#endif
