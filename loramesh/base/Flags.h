/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Flags.h
 * Description : Type-safe enum bit flags.
 *
 ******************************************************************************/

#pragma once

#include <type_traits>

namespace LoRaMesh
{

template<typename Enum>
class Flags
{
    static_assert(std::is_enum_v<Enum>,
                  "Flags<T> requires an enum type.");

public:

    using Underlying = std::underlying_type_t<Enum>;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    constexpr Flags() noexcept = default;

    constexpr Flags(Enum flag) noexcept
        : m_flags(static_cast<Underlying>(flag))
    {
    }

    constexpr explicit Flags(Underlying value) noexcept
        : m_flags(value)
    {
    }

    //----------------------------------------------------------------------
    // Modification
    //----------------------------------------------------------------------

    constexpr void set(Enum flag) noexcept
    {
        m_flags |= static_cast<Underlying>(flag);
    }

    constexpr void clear(Enum flag) noexcept
    {
        m_flags &= ~static_cast<Underlying>(flag);
    }

    constexpr void toggle(Enum flag) noexcept
    {
        m_flags ^= static_cast<Underlying>(flag);
    }

    constexpr void reset() noexcept
    {
        m_flags = 0;
    }

    //----------------------------------------------------------------------
    // Query
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool test(Enum flag) const noexcept
    {
        return (m_flags & static_cast<Underlying>(flag)) != 0;
    }

    [[nodiscard]]
    constexpr bool any() const noexcept
    {
        return m_flags != 0;
    }

    [[nodiscard]]
    constexpr bool none() const noexcept
    {
        return m_flags == 0;
    }

    [[nodiscard]]
    constexpr bool all(Flags flags) const noexcept
    {
        return (m_flags & flags.m_flags) == flags.m_flags;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_flags == 0;
    }

    [[nodiscard]]
    constexpr Underlying value() const noexcept
    {
        return m_flags;
    }

    //----------------------------------------------------------------------
    // Operators
    //----------------------------------------------------------------------

    constexpr Flags& operator|=(Enum flag) noexcept
    {
        set(flag);
        return *this;
    }

    constexpr Flags& operator&=(Enum flag) noexcept
    {
        m_flags &= static_cast<Underlying>(flag);
        return *this;
    }

    constexpr Flags& operator^=(Enum flag) noexcept
    {
        toggle(flag);
        return *this;
    }

    [[nodiscard]]
    constexpr Flags operator|(Enum flag) const noexcept
    {
        Flags result(*this);
        result.set(flag);
        return result;
    }

    [[nodiscard]]
    constexpr Flags operator&(Enum flag) const noexcept
    {
        return Flags(m_flags & static_cast<Underlying>(flag));
    }

    [[nodiscard]]
    constexpr Flags operator^(Enum flag) const noexcept
    {
        return Flags(m_flags ^ static_cast<Underlying>(flag));
    }

    [[nodiscard]]
    constexpr std::size_t count() const noexcept;

    [[nodiscard]]
    constexpr explicit operator bool() const noexcept
    {
        return any();
    }

    [[nodiscard]]
    constexpr bool operator==(Flags rhs) const noexcept
    {
        return m_flags == rhs.m_flags;
    }

private:

    Underlying m_flags = 0;
};

} // namespace LoRaMesh