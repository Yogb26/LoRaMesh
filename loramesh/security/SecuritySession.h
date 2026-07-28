/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecuritySession.h
 *  Description : Security session definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "SecurityKeys.h"
#include "SecurityNonce.h"
#include "SecurityTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Session State
//==============================================================================

enum class SessionState : std::uint8_t
{
    Invalid = 0,

    Created,

    Active,

    Expired,

    Closed
};

//==============================================================================
// Security Session
//==============================================================================

struct SecuritySession
{
    //----------------------------------------------------------------------
    // Identification
    //----------------------------------------------------------------------

    std::uint32_t sessionId = 0;

    KeyId keyId;

    //----------------------------------------------------------------------
    // State
    //----------------------------------------------------------------------

    SessionState state = SessionState::Invalid;

    //----------------------------------------------------------------------
    // Lifetime
    //----------------------------------------------------------------------

    std::uint32_t createdTime = 0;

    std::uint32_t lastActivityTime = 0;

    std::uint32_t expiryTime = 0;

    //----------------------------------------------------------------------
    // Replay Protection
    //----------------------------------------------------------------------

    ReplayCounter transmitCounter;

    ReplayCounter receiveCounter;

    //----------------------------------------------------------------------
    // Nonce Generator
    //----------------------------------------------------------------------

    NonceGenerator nonceGenerator;

    //----------------------------------------------------------------------
    // Statistics
    //----------------------------------------------------------------------

    std::uint32_t packetsEncrypted = 0;

    std::uint32_t packetsDecrypted = 0;

    std::uint32_t authenticationFailures = 0;

    //----------------------------------------------------------------------
    // Validation
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            sessionId != 0 &&
            keyId.valid() &&
            state != SessionState::Invalid;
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
        *this = {};
    }
};

} // namespace LoRaMesh