/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityTypes.h
 *  Description : Common security types.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Security State
//==============================================================================

enum class SecurityState : std::uint8_t
{
    Disabled = 0,
    Initializing,
    Ready,
    Active,
    Error
};

//==============================================================================
// Security Mode
//==============================================================================

enum class SecurityMode : std::uint8_t
{
    None = 0,

    AuthenticationOnly,

    EncryptionOnly,

    AuthenticatedEncryption
};

//==============================================================================
// Encryption Algorithm
//==============================================================================

enum class EncryptionAlgorithm : std::uint8_t
{
    None = 0,

    AES128_CTR,

    AES256_CTR,

    AES128_GCM,

    AES256_GCM,

    ChaCha20,

    ChaCha20_Poly1305
};

//==============================================================================
// Authentication Algorithm
//==============================================================================

enum class AuthenticationAlgorithm : std::uint8_t
{
    None = 0,

    AES_CMAC,

    HMAC_SHA256,

    Poly1305
};

//==============================================================================
// Key Type
//==============================================================================

enum class KeyType : std::uint8_t
{
    Invalid = 0,

    NetworkKey,

    DeviceKey,

    SessionKey,

    GroupKey
};

//==============================================================================
// Key Status
//==============================================================================

enum class KeyStatus : std::uint8_t
{
    Invalid = 0,

    Empty,

    Loaded,

    Active,

    Expired
};

//==============================================================================
// Nonce Type
//==============================================================================

enum class NonceType : std::uint8_t
{
    Random = 0,

    Counter,

    Timestamp,

    Session
};

//==============================================================================
// Security Level
//==============================================================================

enum class SecurityLevel : std::uint8_t
{
    None = 0,

    Low,

    Medium,

    High,

    Critical
};

//==============================================================================
// Packet Security
//==============================================================================

enum class PacketSecurity : std::uint8_t
{
    None = 0,

    Signed,

    Encrypted,

    Authenticated,

    AuthenticatedEncrypted
};

//==============================================================================
// Replay Protection
//==============================================================================

enum class ReplayProtection : std::uint8_t
{
    Disabled = 0,

    Counter,

    Nonce,

    Timestamp
};

} // namespace LoRaMesh