/******************************************************************************
 * LoRaMeshSDK - IPv6Address.h
 ******************************************************************************/

#pragma once

#include <array>
#include <cstdint>

#include "Result.h"

namespace LoRaMesh
{

inline constexpr std::size_t IPv6AddressLength = 16U;

class IPv6Address
{
public:

    using Storage = std::array<std::uint8_t, IPv6AddressLength>;

    constexpr IPv6Address() noexcept = default;

    constexpr explicit IPv6Address(const Storage& bytes) noexcept
        : m_bytes(bytes)
    {
    }

    static Result<IPv6Address> parse(const char* text) noexcept;

    [[nodiscard]]
    constexpr const Storage& bytes() const noexcept
    {
        return m_bytes;
    }

    [[nodiscard]]
    constexpr bool isZero() const noexcept
    {
        for (auto b : m_bytes)
        {
            if (b != 0U)
            {
                return false;
            }
        }
        return true;
    }

    [[nodiscard]]
    Result<void> toString(char* buffer, std::size_t capacity) const noexcept;

private:

    Storage m_bytes{};
};

} // namespace LoRaMesh
