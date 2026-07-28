/******************************************************************************
 * LoRaMeshSDK - DeviceID.h
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "Result.h"

namespace LoRaMesh
{

inline constexpr std::size_t DeviceIdMaxLength = 32U;

class DeviceID
{
public:

    using Storage = std::array<char, DeviceIdMaxLength>;

    constexpr DeviceID() noexcept = default;

    static Result<DeviceID> parse(const char* text) noexcept;

    [[nodiscard]]
    constexpr const char* c_str() const noexcept
    {
        return m_text.data();
    }

    [[nodiscard]]
    constexpr std::size_t length() const noexcept
    {
        return m_length;
    }

    [[nodiscard]]
    bool equals(const DeviceID& other) const noexcept;

    [[nodiscard]]
    Result<void> toString(char* buffer, std::size_t capacity) const noexcept;

private:

    Storage m_text{};
    std::size_t m_length = 0U;
};

} // namespace LoRaMesh
