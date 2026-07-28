/******************************************************************************
 * LoRaMeshSDK - DeviceID.cpp
 ******************************************************************************/

#include "DeviceID.h"
#include "Error.h"

#include <cstring>

namespace LoRaMesh
{

Result<DeviceID> DeviceID::parse(const char* text) noexcept
{
    if (text == nullptr)
    {
        return Result<DeviceID>(ErrorCode::InvalidArgument);
    }

    const std::size_t len = std::strlen(text);
    if (len == 0U || len >= DeviceIdMaxLength)
    {
        return Result<DeviceID>(ErrorCode::InvalidArgument);
    }

    DeviceID id;
    std::memcpy(id.m_text.data(), text, len);
    id.m_text[len] = '\0';
    id.m_length = len;
    return Result<DeviceID>(id);
}

bool DeviceID::equals(const DeviceID& other) const noexcept
{
    return m_length == other.m_length &&
           std::strncmp(m_text.data(), other.m_text.data(), m_length) == 0;
}

Result<void> DeviceID::toString(char* buffer, std::size_t capacity) const noexcept
{
    if (buffer == nullptr || capacity <= m_length)
    {
        return Result<void>(ErrorCode::InvalidArgument);
    }

    std::memcpy(buffer, m_text.data(), m_length);
    buffer[m_length] = '\0';
    return Result<void>();
}

} // namespace LoRaMesh
