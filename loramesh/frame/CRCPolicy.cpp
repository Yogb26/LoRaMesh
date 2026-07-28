/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : CRCPolicy.cpp
 *  Description : CRC implementations.
 *
 ******************************************************************************/

#include "CRCPolicy.h"

namespace LoRaMesh
{
namespace Frame
{

//==============================================================================
// CRC-8
// Polynomial : 0x07
//==============================================================================

std::uint8_t CRCPolicy::crc8(
    const std::uint8_t* data,
    std::size_t length) noexcept
{
    std::uint8_t crc = 0x00;

    while (length--)
    {
        crc ^= *data++;

        for (std::uint8_t i = 0; i < 8; ++i)
        {
            if (crc & 0x80)
            {
                crc = static_cast<std::uint8_t>((crc << 1) ^ 0x07);
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

//==============================================================================
// CRC16 CCITT-FALSE
// Polynomial : 0x1021
// Initial    : 0xFFFF
//==============================================================================

std::uint16_t CRCPolicy::crc16(
    const std::uint8_t* data,
    std::size_t length) noexcept
{
    std::uint16_t crc = 0xFFFF;

    while (length--)
    {
        crc ^= static_cast<std::uint16_t>(*data++) << 8;

        for (std::uint8_t i = 0; i < 8; ++i)
        {
            if (crc & 0x8000)
            {
                crc = static_cast<std::uint16_t>((crc << 1) ^ 0x1021);
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

//==============================================================================
// CRC32 IEEE
// Polynomial : 0xEDB88320
//==============================================================================

std::uint32_t CRCPolicy::crc32(
    const std::uint8_t* data,
    std::size_t length) noexcept
{
    std::uint32_t crc = 0xFFFFFFFF;

    while (length--)
    {
        crc ^= *data++;

        for (std::uint8_t i = 0; i < 8; ++i)
        {
            if (crc & 1U)
            {
                crc = (crc >> 1U) ^ 0xEDB88320U;
            }
            else
            {
                crc >>= 1U;
            }
        }
    }

    return ~crc;
}

//==============================================================================
// Verify CRC16
//==============================================================================

bool CRCPolicy::verify16(
    const std::uint8_t* data,
    std::size_t length,
    std::uint16_t expected) noexcept
{
    return crc16(data, length) == expected;
}

//==============================================================================
// Verify CRC32
//==============================================================================

bool CRCPolicy::verify32(
    const std::uint8_t* data,
    std::size_t length,
    std::uint32_t expected) noexcept
{
    return crc32(data, length) == expected;
}

} // namespace Frame
} // namespace LoRaMesh