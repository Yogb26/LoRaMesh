/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityConfig.h
 *  Description : Security configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "SecurityTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Security Configuration
//==============================================================================

struct SecurityConfig
{
    //--------------------------------------------------------------------------
    // General
    //--------------------------------------------------------------------------

    bool enabled = false;

    SecurityMode mode = SecurityMode::AuthenticatedEncryption;

    SecurityLevel level = SecurityLevel::High;

    //--------------------------------------------------------------------------
    // Cryptography
    //--------------------------------------------------------------------------

    EncryptionAlgorithm encryption =
        EncryptionAlgorithm::AES128_GCM;

    AuthenticationAlgorithm authentication =
        AuthenticationAlgorithm::AES_CMAC;

    //--------------------------------------------------------------------------
    // Key Management
    //--------------------------------------------------------------------------

    KeyType defaultKeyType =
        KeyType::NetworkKey;

    std::uint16_t keyLifetime = 86400;          // seconds

    bool allowKeyRotation = true;

    //--------------------------------------------------------------------------
    // Nonce
    //--------------------------------------------------------------------------

    NonceType nonceType =
        NonceType::Counter;

    std::uint8_t nonceSize = 12;

    //--------------------------------------------------------------------------
    // Authentication
    //--------------------------------------------------------------------------

    std::uint8_t authenticationTagSize = 16;

    bool authenticateBroadcast = false;

    //--------------------------------------------------------------------------
    // Replay Protection
    //--------------------------------------------------------------------------

    ReplayProtection replayProtection =
        ReplayProtection::Counter;

    std::uint32_t replayWindow = 32;

    //--------------------------------------------------------------------------
    // Packet Security
    //--------------------------------------------------------------------------

    PacketSecurity packetSecurity =
        PacketSecurity::AuthenticatedEncrypted;

    //--------------------------------------------------------------------------
    // Random Number Generator
    //--------------------------------------------------------------------------

    bool useHardwareRandom = true;

    //--------------------------------------------------------------------------
    // Validation
    //--------------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            nonceSize >= 8 &&
            nonceSize <= 16 &&
            authenticationTagSize >= 8 &&
            authenticationTagSize <= 16 &&
            replayWindow > 0;
    }

    //--------------------------------------------------------------------------
    // Defaults
    //--------------------------------------------------------------------------

    [[nodiscard]]
    static constexpr SecurityConfig Default() noexcept
    {
        return {};
    }
};

} // namespace LoRaMesh