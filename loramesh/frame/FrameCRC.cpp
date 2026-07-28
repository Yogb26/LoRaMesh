/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameCRC.cpp
 *  Description : CRC algorithm implementations for frame validation.
 *
 ******************************************************************************/

#include "FrameCRC.h"

#include "CRCPolicy.h"

namespace LoRaMesh
{
namespace Frame
{

std::uint8_t CRC::crc8(
    const void* data,
    std::size_t length) noexcept
{
    return CRCPolicy::crc8(
        static_cast<const std::uint8_t*>(data),
        length);
}

std::uint16_t CRC::crc16(
    const void* data,
    std::size_t length) noexcept
{
    return CRCPolicy::crc16(
        static_cast<const std::uint8_t*>(data),
        length);
}

std::uint32_t CRC::crc32(
    const void* data,
    std::size_t length) noexcept
{
    return CRCPolicy::crc32(
        static_cast<const std::uint8_t*>(data),
        length);
}

bool CRC::verify16(
    const void* data,
    std::size_t length,
    std::uint16_t expected) noexcept
{
    return CRCPolicy::verify16(
        static_cast<const std::uint8_t*>(data),
        length,
        expected);
}

bool CRC::verify32(
    const void* data,
    std::size_t length,
    std::uint32_t expected) noexcept
{
    return CRCPolicy::verify32(
        static_cast<const std::uint8_t*>(data),
        length,
        expected);
}

} // namespace Frame
} // namespace LoRaMesh
