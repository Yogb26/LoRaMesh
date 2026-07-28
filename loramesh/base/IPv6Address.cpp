/******************************************************************************
 * LoRaMeshSDK - IPv6Address.cpp
 ******************************************************************************/

#include "IPv6Address.h"
#include "Error.h"

#include <cstring>

namespace LoRaMesh
{

namespace
{

int hexValue(char c) noexcept
{
    if (c >= '0' && c <= '9')
    {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f')
    {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F')
    {
        return c - 'A' + 10;
    }
    return -1;
}

} // namespace

Result<IPv6Address> IPv6Address::parse(const char* text) noexcept
{
    if (text == nullptr)
    {
        return Result<IPv6Address>(ErrorCode::InvalidArgument);
    }

    IPv6Address::Storage bytes{};
    std::size_t byteIndex = 0U;
    int nibble = -1;
    bool compressed = false;
    std::size_t compressStart = 0U;

    for (const char* p = text; ; ++p)
    {
        const char c = *p;

        if (c == ':')
        {
            if (*(p + 1) == ':')
            {
                if (compressed)
                {
                    return Result<IPv6Address>(ErrorCode::InvalidArgument);
                }
                compressed = true;
                compressStart = byteIndex;
                ++p;
            }
            continue;
        }

        if (c == '\0')
        {
            break;
        }

        const int value = hexValue(c);
        if (value < 0)
        {
            return Result<IPv6Address>(ErrorCode::InvalidArgument);
        }

        if (nibble < 0)
        {
            nibble = value;
        }
        else
        {
            if (byteIndex >= IPv6AddressLength)
            {
                return Result<IPv6Address>(ErrorCode::InvalidArgument);
            }
            bytes[byteIndex++] = static_cast<std::uint8_t>((nibble << 4) | value);
            nibble = -1;
        }
    }

    if (nibble >= 0)
    {
        if (byteIndex >= IPv6AddressLength)
        {
            return Result<IPv6Address>(ErrorCode::InvalidArgument);
        }
        bytes[byteIndex++] = static_cast<std::uint8_t>(nibble << 4);
    }

    if (compressed && byteIndex < IPv6AddressLength)
    {
        const std::size_t tail = byteIndex - compressStart;
        const std::size_t shift = IPv6AddressLength - byteIndex;

        for (std::size_t i = compressStart + tail; i > compressStart; --i)
        {
            bytes[i + shift - 1U] = bytes[i - 1U];
        }

        for (std::size_t i = compressStart; i < compressStart + shift; ++i)
        {
            bytes[i] = 0U;
        }

        byteIndex = IPv6AddressLength;
    }

    if (byteIndex != IPv6AddressLength)
    {
        return Result<IPv6Address>(ErrorCode::InvalidArgument);
    }

    return Result<IPv6Address>(IPv6Address(bytes));
}

Result<void> IPv6Address::toString(char* buffer, std::size_t capacity) const noexcept
{
    if (buffer == nullptr || capacity < 40U)
    {
        return Result<void>(ErrorCode::InvalidArgument);
    }

    static const char hex[] = "0123456789ABCDEF";
    std::size_t pos = 0U;

    for (std::size_t i = 0U; i < IPv6AddressLength; i += 2U)
    {
        if (i > 0U)
        {
            buffer[pos++] = ':';
        }
        buffer[pos++] = hex[(m_bytes[i] >> 4U) & 0x0FU];
        buffer[pos++] = hex[m_bytes[i] & 0x0FU];
        buffer[pos++] = hex[(m_bytes[i + 1U] >> 4U) & 0x0FU];
        buffer[pos++] = hex[m_bytes[i + 1U] & 0x0FU];
    }
    buffer[pos] = '\0';
    return Result<void>();
}

} // namespace LoRaMesh
