/******************************************************************************
 * LoRaMeshSDK - UUID.h
 ******************************************************************************/

#pragma once

#include <array>
#include <cstdint>

#include "Result.h"

namespace LoRaMesh
{

inline constexpr std::size_t UUIDLength = 16U;

class UUID
{
public:

    using Storage = std::array<std::uint8_t, UUIDLength>;

    constexpr UUID() noexcept = default;

    constexpr explicit UUID(const Storage& bytes) noexcept
        : m_bytes(bytes)
    {
    }

    static Result<UUID> parse(const char* text) noexcept;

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
