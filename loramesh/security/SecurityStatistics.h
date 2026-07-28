/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityStatistics.h
 *  Description : Security runtime statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

//==============================================================================
// Security Statistics
//==============================================================================

struct SecurityStatistics
{
    //--------------------------------------------------------------------------
    // Encryption
    //--------------------------------------------------------------------------

    std::uint32_t packetsEncrypted = 0;

    std::uint32_t packetsDecrypted = 0;

    std::uint64_t bytesEncrypted = 0;

    std::uint64_t bytesDecrypted = 0;

    //--------------------------------------------------------------------------
    // Authentication
    //--------------------------------------------------------------------------

    std::uint32_t authenticationSuccess = 0;

    std::uint32_t authenticationFailures = 0;

    std::uint32_t signaturesGenerated = 0;

    std::uint32_t signaturesVerified = 0;

    //--------------------------------------------------------------------------
    // Replay Protection
    //--------------------------------------------------------------------------

    std::uint32_t replayPacketsDetected = 0;

    std::uint32_t invalidNonces = 0;

    std::uint32_t invalidCounters = 0;

    //--------------------------------------------------------------------------
    // Key Management
    //--------------------------------------------------------------------------

    std::uint32_t keysLoaded = 0;

    std::uint32_t keysGenerated = 0;

    std::uint32_t keysRotated = 0;

    std::uint32_t keysExpired = 0;

    std::uint32_t keyErrors = 0;

    //--------------------------------------------------------------------------
    // Sessions
    //--------------------------------------------------------------------------

    std::uint32_t sessionsCreated = 0;

    std::uint32_t sessionsClosed = 0;

    std::uint32_t sessionTimeouts = 0;

    //--------------------------------------------------------------------------
    // Random Number Generator
    //--------------------------------------------------------------------------

    std::uint32_t randomRequests = 0;

    std::uint64_t randomBytesGenerated = 0;

    std::uint32_t randomFailures = 0;

    //--------------------------------------------------------------------------
    // Crypto Errors
    //--------------------------------------------------------------------------

    std::uint32_t encryptionFailures = 0;

    std::uint32_t decryptionFailures = 0;

    std::uint32_t verificationFailures = 0;

    std::uint32_t internalErrors = 0;

    //--------------------------------------------------------------------------
    // Utilities
    //--------------------------------------------------------------------------

    void reset() noexcept
    {
        *this = {};
    }

    [[nodiscard]]
    constexpr std::uint64_t totalBytesProcessed() const noexcept
    {
        return bytesEncrypted + bytesDecrypted;
    }

    [[nodiscard]]
    constexpr std::uint32_t totalPacketsProcessed() const noexcept
    {
        return packetsEncrypted + packetsDecrypted;
    }

    [[nodiscard]]
    constexpr std::uint32_t totalAuthenticationEvents() const noexcept
    {
        return authenticationSuccess +
               authenticationFailures;
    }

    [[nodiscard]]
    constexpr std::uint32_t totalCryptoFailures() const noexcept
    {
        return encryptionFailures +
               decryptionFailures +
               verificationFailures +
               internalErrors;
    }
};

} // namespace LoRaMesh