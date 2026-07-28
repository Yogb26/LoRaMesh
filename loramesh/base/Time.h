#pragma once

#include <cstdint>
#include <limits>

namespace LoRaMesh
{

    template <typename Rep>
    class Duration
    {
    public:
        constexpr Duration() noexcept = default;

        explicit constexpr Duration(Rep value) noexcept
            : m_value(value)
        {
        }

        [[nodiscard]]
        constexpr Rep count() const noexcept
        {
            return m_value;
        }

        [[nodiscard]]
        constexpr Duration operator+(Duration rhs) const noexcept
        {
            return Duration(m_value + rhs.m_value);
        }

        [[nodiscard]]
        constexpr Duration operator-(Duration rhs) const noexcept
        {
            return Duration(m_value - rhs.m_value);
        }

        [[nodiscard]]
        constexpr Duration operator*(Rep value) const noexcept
        {
            return Duration(m_value * value);
        }

        [[nodiscard]]
        constexpr Duration operator/(Rep value) const noexcept
        {
            return Duration(m_value / value);
        }

        [[nodiscard]]
        constexpr bool operator==(Duration rhs) const noexcept
        {
            return m_value == rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator!=(Duration rhs) const noexcept
        {
            return m_value != rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator<(Duration rhs) const noexcept
        {
            return m_value < rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator<=(Duration rhs) const noexcept
        {
            return m_value <= rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator>(Duration rhs) const noexcept
        {
            return m_value > rhs.m_value;
        }

        [[nodiscard]]
        constexpr bool operator>=(Duration rhs) const noexcept
        {
            return m_value >= rhs.m_value;
        }

        [[nodiscard]]
        static constexpr Duration zero() noexcept
        {
            return Duration(0);
        }

        [[nodiscard]]
        static constexpr Duration zero() noexcept
        {
            return Duration(0);
        }

        [[nodiscard]]
        static constexpr Duration min() noexcept
        {
            return Duration(
                std::numeric_limits<Rep>::lowest());
        }

        constexpr Duration &operator+=(Duration rhs) noexcept
        {
            m_value += rhs.m_value;
            return *this;
        }

        constexpr Duration &operator-=(Duration rhs) noexcept
        {
            m_value -= rhs.m_value;
            return *this;
        }

        constexpr Duration &operator*=(Rep value) noexcept
        {
            m_value *= value;
            return *this;
        }

        constexpr Duration &operator/=(Rep value) noexcept
        {
            m_value /= value;
            return *this;
        }

    private:
        Rep m_value = 0;
    };

    using Microseconds = Duration<std::uint32_t>;
    using Milliseconds = Duration<std::uint32_t>;
    using Seconds = Duration<std::uint32_t>;
    using Minutes = Duration<std::uint32_t>;
    using Hours = Duration<std::uint32_t>;

}