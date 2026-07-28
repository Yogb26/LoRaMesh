/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : MeshAddress.h
 *  Description : Mesh network address class.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "MeshConstants.h"

namespace LoRaMesh
{

//==============================================================================
// Mesh Address
//==============================================================================

class MeshAddress
{
public:

    using ValueType = std::uint16_t;

    //--------------------------------------------------------------------------
    // Constructors
    //--------------------------------------------------------------------------

    constexpr MeshAddress() noexcept = default;

    explicit constexpr MeshAddress(ValueType value) noexcept
        : m_value(value)
    {
    }

    //--------------------------------------------------------------------------
    // Accessors
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr ValueType value() const noexcept
    {
        return m_value;
    }

    //--------------------------------------------------------------------------
    // Address Type
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return m_value != MeshConstants::InvalidAddress;
    }

    [[nodiscard]]
    constexpr explicit operator bool() const noexcept
    {
        return valid();
    }

    [[nodiscard]]
    constexpr bool isBroadcast() const noexcept
    {
        return m_value == MeshConstants::BroadcastAddress;
    }

    [[nodiscard]]
    constexpr bool isUnicast() const noexcept
    {
        return valid() && !isBroadcast();
    }

    [[nodiscard]]
    constexpr bool isInvalid() const noexcept
    {
        return !valid();
    }

    //--------------------------------------------------------------------------
    // Operators
    //--------------------------------------------------------------------------

    constexpr bool operator==(const MeshAddress& other) const noexcept
    {
        return m_value == other.m_value;
    }

    constexpr bool operator!=(const MeshAddress& other) const noexcept
    {
        return !(*this == other);
    }

    constexpr bool operator<(const MeshAddress& other) const noexcept
    {
        return m_value < other.m_value;
    }

    constexpr bool operator>(const MeshAddress& other) const noexcept
    {
        return m_value > other.m_value;
    }

    constexpr bool operator<=(const MeshAddress& other) const noexcept
    {
        return !(*this > other);
    }

    constexpr bool operator>=(const MeshAddress& other) const noexcept
    {
        return !(*this < other);
    }

    //--------------------------------------------------------------------------
    // Static Factory Methods
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static constexpr MeshAddress Invalid() noexcept
    {
        return MeshAddress(MeshConstants::InvalidAddress);
    }

    [[nodiscard]]
    static constexpr MeshAddress Broadcast() noexcept
    {
        return MeshAddress(MeshConstants::BroadcastAddress);
    }

    [[nodiscard]]
    static constexpr MeshAddress Coordinator() noexcept
    {
        return MeshAddress(1);
    }

    constexpr void reset() noexcept
    {
        m_value = MeshConstants::InvalidAddress;
    }

    [[nodiscard]]
    constexpr ValueType serialize() const noexcept
    {
        return m_value;
    }

    constexpr void deserialize(ValueType value) noexcept
    {
        m_value = value;
    }
    
    [[nodiscard]]
    constexpr std::size_t hash() const noexcept
    {
        return static_cast<std::size_t>(m_value);
    }

    constexpr MeshAddress&
    operator++() noexcept
    {
        ++m_value;
        return *this;
    }

    constexpr MeshAddress
    operator+(ValueType value) const noexcept
    {
        return MeshAddress(m_value + value);
    }

    [[nodiscard]]
    static constexpr MeshAddress Maximum() noexcept
    {
        return MeshAddress(
            MeshConstants::MaximumAddress);
    }

private:

    ValueType m_value { MeshConstants::InvalidAddress };
};

} // namespace LoRaMesh