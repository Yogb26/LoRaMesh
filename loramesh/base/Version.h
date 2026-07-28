/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Version.h
 * Description : SDK version representation.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

    class Version
    {
    public:
        constexpr Version() noexcept = default;

        constexpr Version(
            std::uint8_t major,
            std::uint8_t minor,
            std::uint16_t patch) noexcept
            : m_value(
                  (static_cast<std::uint32_t>(major) << 24) |
                  (static_cast<std::uint32_t>(minor) << 16) |
                  static_cast<std::uint32_t>(patch))
        {
        }

        [[nodiscard]]
        constexpr std::uint8_t major() const noexcept
        {
            return static_cast<std::uint8_t>(m_value >> 24);
        }

        [[nodiscard]]
        constexpr std::uint8_t minor() const noexcept
        {
            return static_cast<std::uint8_t>(m_value >> 16);
        }

        [[nodiscard]]
        constexpr std::uint16_t patch() const noexcept
        {
            return static_cast<std::uint16_t>(m_value & 0xFFFF);
        }

        [[nodiscard]]
        constexpr std::uint32_t value() const noexcept
        {
            return m_value;
        }

        //----------------------------------------------------------------------
        // Comparison Operators
        //----------------------------------------------------------------------

        [[nodiscard]]
        constexpr bool operator==(const Version &rhs) const noexcept
        {
            return m_value == rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator!=(const Version &rhs) const noexcept
        {
            return m_value != rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator<(const Version &rhs) const noexcept
        {
            return m_value < rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator<=(const Version &rhs) const noexcept
        {
            return m_value <= rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator>(const Version &rhs) const noexcept
        {
            return m_value > rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator>=(const Version &rhs) const noexcept
        {
            return m_value >= rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool isValid() const noexcept
        {
            return m_value != 0;
        }

        [[nodiscard]]
        constexpr bool isZero() const noexcept
        {
            return m_value == 0;
        }

        constexpr void clear() noexcept
        {
            m_value = 0;
        }

    private:
        std::uint32_t m_value = 0;
    };

} // namespace LoRaMesh