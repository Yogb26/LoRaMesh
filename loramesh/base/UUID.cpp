/******************************************************************************
 * LoRaMeshSDK - UUID.cpp
 ******************************************************************************/

#include "UUID.h"
#include "Error.h"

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

Result<UUID> UUID::parse(const char* text) noexcept
{
    if (text == nullptr)
    {
        return Result<UUID>(ErrorCode::InvalidArgument);
    }

    UUID::Storage bytes{};
    std::size_t byteIndex = 0U;
    int nibble = -1;

    for (const char* p = text; *p != '\0'; ++p)
    {
        const char c = *p;
        if (c == '-')
        {
            continue;
        }

        const int value = hexValue(c);
        if (value < 0)
        {
            return Result<UUID>(ErrorCode::InvalidArgument);
        }

        if (nibble < 0)
        {
            nibble = value;
        }
        else
        {
            if (byteIndex >= UUIDLength)
            {
                return Result<UUID>(ErrorCode::InvalidArgument);
            }
            bytes[byteIndex++] = static_cast<std::uint8_t>((nibble << 4) | value);
            nibble = -1;
        }
    }

    if (nibble >= 0 || byteIndex != UUIDLength)
    {
        return Result<UUID>(ErrorCode::InvalidArgument);
    }

    return Result<UUID>(UUID(bytes));
}

Result<void> UUID::toString(char* buffer, std::size_t capacity) const noexcept
{
    if (buffer == nullptr || capacity < 37U)
    {
        return Result<void>(ErrorCode::InvalidArgument);
    }

    static const char hex[] = "0123456789ABCDEF";
    std::size_t pos = 0U;

    for (std::size_t i = 0U; i < UUIDLength; ++i)
    {
        if (i == 4U || i == 6U || i == 8U || i == 10U)
        {
            buffer[pos++] = '-';
        }
        buffer[pos++] = hex[(m_bytes[i] >> 4U) & 0x0FU];
        buffer[pos++] = hex[m_bytes[i] & 0x0FU];
    }
    buffer[pos] = '\0';
    return Result<void>();
}

} // namespace LoRaMesh
