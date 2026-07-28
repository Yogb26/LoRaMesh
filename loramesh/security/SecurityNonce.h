/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityNonce.h
 *  Description : Nonce and replay counter definitions.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstdint>

#include "SecurityTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Constants
//==============================================================================

inline constexpr std::size_t MaxNonceSize = 16;

//==============================================================================
// Security Nonce
//==============================================================================

struct SecurityNonce
{
    std::array<std::uint8_t, MaxNonceSize> value{};

    std::uint8_t length = 12;

    NonceType type = NonceType::Counter;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return length >= 8 &&
               length <= MaxNonceSize;
    }

    void clear() noexcept
    {
        value.fill(0);
        *this = {};
    }

    constexpr bool operator==(const SecurityNonce&) const noexcept = default;
};

//==============================================================================
// Replay Counter
//==============================================================================

struct ReplayCounter
{
    std::uint64_t value = 0;

    [[nodiscard]]
    constexpr std::uint64_t next() noexcept
    {
        return ++value;
    }

    void reset() noexcept
    {
        value = 0;
    }
};

//==============================================================================
// Nonce Generator
//==============================================================================

class NonceGenerator
{
public:

    explicit NonceGenerator(
        NonceType type = NonceType::Counter) noexcept
        :
        m_type(type)
    {
    }

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    void reset() noexcept
    {
        m_counter.reset();
    }

    //----------------------------------------------------------------------
    // Generation
    //----------------------------------------------------------------------

    [[nodiscard]]
    SecurityNonce generate() noexcept;

    //----------------------------------------------------------------------
    // Configuration
    //----------------------------------------------------------------------

    void setType(NonceType type) noexcept
    {
        m_type = type;
    }

    [[nodiscard]]
    constexpr NonceType type() const noexcept
    {
        return m_type;
    }

private:

    NonceType m_type;

    ReplayCounter m_counter;
};

} // namespace LoRaMesh