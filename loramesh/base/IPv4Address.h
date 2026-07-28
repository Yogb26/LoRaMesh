/******************************************************************************
 * LoRaMeshSDK - IPv4Address.h
 ******************************************************************************/

#pragma once

#include <array>
#include <cstdint>

#include "Result.h"

namespace LoRaMesh
{

class IPv4Address
{
public:

    using Storage = std::array<std::uint8_t, 4U>;

    constexpr IPv4Address() noexcept = default;

    constexpr IPv4Address(std::uint8_t a, std::uint8_t b, std::uint8_t c, std::uint8_t d) noexcept
        : m_bytes{a, b, c, d}
    {
    }

    constexpr explicit IPv4Address(const Storage& bytes) noexcept
        : m_bytes(bytes)
    {
    }

    static Result<IPv4Address> parse(const char* text) noexcept;

    [[nodiscard]]
    constexpr const Storage& bytes() const noexcept
    {
        return m_bytes;
    }

    [[nodiscard]]
    constexpr std::uint32_t toUint32() const noexcept
    {
        return (static_cast<std::uint32_t>(m_bytes[0]) << 24U) |
               (static_cast<std::uint32_t>(m_bytes[1]) << 16U) |
               (static_cast<std::uint32_t>(m_bytes[2]) << 8U) |
               static_cast<std::uint32_t>(m_bytes[3]);
    }

    [[nodiscard]]
    Result<void> toString(char* buffer, std::size_t capacity) const noexcept;

private:

    Storage m_bytes{};
};

} // namespace LoRaMesh
