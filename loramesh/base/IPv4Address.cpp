/******************************************************************************
 * LoRaMeshSDK - IPv4Address.cpp
 ******************************************************************************/

#include "IPv4Address.h"
#include "Error.h"

#include <cstdio>

namespace LoRaMesh
{

Result<IPv4Address> IPv4Address::parse(const char* text) noexcept
{
    if (text == nullptr)
    {
        return Result<IPv4Address>(ErrorCode::InvalidArgument);
    }

    unsigned int a = 0U;
    unsigned int b = 0U;
    unsigned int c = 0U;
    unsigned int d = 0U;

    if (std::sscanf(text, "%u.%u.%u.%u", &a, &b, &c, &d) != 4)
    {
        return Result<IPv4Address>(ErrorCode::InvalidArgument);
    }

    if (a > 255U || b > 255U || c > 255U || d > 255U)
    {
        return Result<IPv4Address>(ErrorCode::InvalidArgument);
    }

    return Result<IPv4Address>(IPv4Address(static_cast<std::uint8_t>(a),
                                           static_cast<std::uint8_t>(b),
                                           static_cast<std::uint8_t>(c),
                                           static_cast<std::uint8_t>(d)));
}

Result<void> IPv4Address::toString(char* buffer, std::size_t capacity) const noexcept
{
    if (buffer == nullptr || capacity < 16U)
    {
        return Result<void>(ErrorCode::InvalidArgument);
    }

    std::snprintf(buffer,
                  capacity,
                  "%u.%u.%u.%u",
                  m_bytes[0],
                  m_bytes[1],
                  m_bytes[2],
                  m_bytes[3]);
    return Result<void>();
}

} // namespace LoRaMesh
