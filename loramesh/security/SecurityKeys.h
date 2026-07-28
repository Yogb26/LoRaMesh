/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityKeys.h
 *  Description : Security key definitions.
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

inline constexpr std::size_t MaxKeySize = 32;      // 256-bit
inline constexpr std::size_t MaxKeyIdSize = 16;

//==============================================================================
// Key Identifier
//==============================================================================

struct KeyId
{
    std::array<std::uint8_t, MaxKeyIdSize> value{};

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        for (auto b : value)
        {
            if (b != 0)
            {
                return true;
            }
        }

        return false;
    }

    void clear() noexcept
    {
        value.fill(0);
    }

    constexpr bool operator==(const KeyId&) const noexcept = default;
};

//==============================================================================
// Security Key
//==============================================================================

struct SecurityKey
{
    //----------------------------------------------------------------------
    // Identification
    //----------------------------------------------------------------------

    KeyId id;

    KeyType type = KeyType::Invalid;

    KeyStatus status = KeyStatus::Empty;

    //----------------------------------------------------------------------
    // Key Material
    //----------------------------------------------------------------------

    std::array<std::uint8_t, MaxKeySize> data{};

    std::uint8_t length = 0;

    //----------------------------------------------------------------------
    // Lifetime
    //----------------------------------------------------------------------

    std::uint32_t createdTime = 0;

    std::uint32_t activationTime = 0;

    std::uint32_t expiryTime = 0;

    //----------------------------------------------------------------------
    // Attributes
    //----------------------------------------------------------------------

    bool exportable = false;

    bool persistent = false;

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            id.valid() &&
            status != KeyStatus::Empty &&
            type != KeyType::Invalid &&
            length > 0 &&
            length <= MaxKeySize;
    }

    [[nodiscard]]
    constexpr bool expired(std::uint32_t now) const noexcept
    {
        return
            expiryTime != 0 &&
            now >= expiryTime;
    }

    //----------------------------------------------------------------------
    // Utilities
    //----------------------------------------------------------------------

    void clear() noexcept
    {
        data.fill(0);
        *this = {};
    }
};

//==============================================================================
// Key Information
//==============================================================================

struct KeyInfo
{
    KeyId id;

    KeyType type = KeyType::Invalid;

    KeyStatus status = KeyStatus::Empty;

    std::uint8_t length = 0;

    std::uint32_t createdTime = 0;

    std::uint32_t expiryTime = 0;
};

} // namespace LoRaMesh