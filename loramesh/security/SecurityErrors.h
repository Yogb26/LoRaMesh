/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityErrors.h
 *  Description : Security error definitions.
 *
 ******************************************************************************/

#pragma once

#include "../error/Error.h"

namespace LoRaMesh
{

//==============================================================================
// Security Error Codes
//==============================================================================

enum class SecurityError : ErrorCode
{
    //--------------------------------------------------------------------------
    // General
    //--------------------------------------------------------------------------

    None = 0,

    NotInitialized,

    AlreadyInitialized,

    Disabled,

    InvalidConfiguration,

    UnsupportedOperation,

    //----------------------------------------------------------------------
    // Keys
    //----------------------------------------------------------------------

    InvalidKey,

    KeyNotFound,

    KeyExpired,

    KeyAlreadyExists,

    KeyGenerationFailed,

    KeyRotationFailed,

    //----------------------------------------------------------------------
    // Encryption
    //----------------------------------------------------------------------

    EncryptionFailed,

    DecryptionFailed,

    UnsupportedCipher,

    InvalidCipher,

    InvalidKeyLength,

    InvalidNonce,

    //----------------------------------------------------------------------
    // Authentication
    //----------------------------------------------------------------------

    AuthenticationFailed,

    InvalidAuthenticationTag,

    SignatureVerificationFailed,

    //----------------------------------------------------------------------
    // Replay Protection
    //----------------------------------------------------------------------

    ReplayDetected,

    InvalidCounter,

    CounterOverflow,

    NonceReuseDetected,

    //----------------------------------------------------------------------
    // Random Number Generator
    //----------------------------------------------------------------------

    RandomGenerationFailed,

    EntropyUnavailable,

    //----------------------------------------------------------------------
    // Packet
    //----------------------------------------------------------------------

    PacketTooSmall,

    PacketTooLarge,

    InvalidPacket,

    InvalidHeader,

    InvalidPayload,

    //----------------------------------------------------------------------
    // Session
    //----------------------------------------------------------------------

    SessionNotFound,

    SessionExpired,

    SessionLimitReached,

    //----------------------------------------------------------------------
    // Internal
    //----------------------------------------------------------------------

    InternalError,

    OperationTimedOut
};

} // namespace LoRaMesh