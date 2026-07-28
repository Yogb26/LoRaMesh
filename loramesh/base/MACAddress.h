/******************************************************************************
 * LoRaMeshSDK - MACAddress.h
 ******************************************************************************/

#pragma once

#include "Result.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace LoRaMesh
{

inline constexpr std::size_t MacAddressLength = 6U;

class MACAddress
{
public:

    using Storage = std::array<std::uint8_t, MacAddressLength>;

    constexpr MACAddress() noexcept = default;

    constexpr explicit MACAddress(const Storage& bytes) noexcept
        : m_bytes(bytes)
    {
    }

    static Result<MACAddress> parse(const char* text) noexcept;

    [[nodiscard]]
    constexpr const Storage& bytes() const noexcept
    {
        return m_bytes;
    }

    [[nodiscard]]
    constexpr std::uint8_t operator[](std::size_t index) const noexcept
    {
        return m_bytes[index];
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
    constexpr bool isBroadcast() const noexcept
    {
        for (auto b : m_bytes)
        {
            if (b != 0xFFU)
            {
                return false;
            }
        }
        return true;
    }

    [[nodiscard]]
    bool equals(const MACAddress& other) const noexcept
    {
        return m_bytes == other.m_bytes;
    }

    [[nodiscard]]
    Result<void> toString(char* buffer, std::size_t capacity) const noexcept;

private:

    Storage m_bytes{};
};

} // namespace LoRaMesh
