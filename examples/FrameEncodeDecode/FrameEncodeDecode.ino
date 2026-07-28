/**
 * @file FrameEncodeDecode.ino
 * @brief Encode a frame, serialize to bytes, decode and verify payload.
 *
 * Arduino IDE : File → Examples → LoRaMeshSDK → FrameEncodeDecode
 * PlatformIO  : cd examples/FrameEncodeDecode && pio run -t upload
 */

#include <Arduino.h>

#include <loramesh/frame/FrameDecoder.h>
#include <loramesh/frame/FrameEncoder.h>

#include <cstring>

using namespace LoRaMesh;
using namespace LoRaMesh::Frame;
using TransportFrame = LoRaMesh::Frame::Frame;

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println(F("\n=== LoRaMeshSDK FrameEncodeDecode ==="));

    FrameEncoder encoder;
    FrameDecoder decoder;
    TransportFrame encoded{};
    TransportFrame decoded{};

    const char message[] = "LoRa-Mesh-Frame-Test";

    const auto encResult = encoder.encode(
        reinterpret_cast<const std::uint8_t*>(message),
        sizeof(message) - 1U,
        FrameType::Data,
        0U,
        encoded);

    if (!encResult)
    {
        Serial.println(F("[FAIL] encode"));
        return;
    }

    Serial.printf("[encode] SOF=0x%04X len=%u payload=%u crc=0x%04X\n",
                  encoded.header.startOfFrame,
                  encoded.header.length,
                  static_cast<unsigned>(encoded.payloadSize),
                  encoded.crc);

    uint8_t raw[MaxFrameSize] = {};
    const size_t rawSize = encoded.header.length;

    std::memcpy(raw, &encoded.header, sizeof(encoded.header));
    std::memcpy(raw + HeaderSize, encoded.payload.data(), encoded.payloadSize);
    std::memcpy(raw + HeaderSize + encoded.payloadSize, &encoded.crc, sizeof(encoded.crc));

    const auto decResult = decoder.decode(raw, rawSize, decoded);
    if (!decResult)
    {
        Serial.println(F("[FAIL] decode"));
        return;
    }

    const bool match =
        (decoded.payloadSize == encoded.payloadSize) &&
        (std::memcmp(decoded.payload.data(), encoded.payload.data(), decoded.payloadSize) == 0);

    Serial.printf("[decode] payload=%u bytes\n",
                  static_cast<unsigned>(decoded.payloadSize));
    Serial.println(match ? F("[PASS] round-trip OK") : F("[FAIL] payload mismatch"));
}

void loop() {}
