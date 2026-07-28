/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityManager.h
 *  Description : Security subsystem manager.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../base/FixedVector.h"
#include "../error/Result.h"

#include "SecurityConfig.h"
#include "SecurityCrypto.h"
#include "SecurityErrors.h"
#include "SecurityKeys.h"
#include "SecurityPacket.h"
#include "SecuritySession.h"
#include "SecurityStatistics.h"

namespace LoRaMesh
{

template<
    std::size_t MaxKeys,
    std::size_t MaxSessions>
class SecurityManager
{
public:

    using KeyContainer =
        FixedVector<SecurityKey, MaxKeys>;

    using SessionContainer =
        FixedVector<SecuritySession, MaxSessions>;

    SecurityManager(
        ICryptoProvider& crypto,
        const SecurityConfig& config) noexcept
        :
        m_crypto(crypto),
        m_config(config)
    {
    }

    SecurityManager(const SecurityManager&) = delete;
    SecurityManager& operator=(const SecurityManager&) = delete;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    Result<void> initialize() noexcept;

    Result<void> start() noexcept;

    Result<void> stop() noexcept;

    void reset() noexcept;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Key Management
    //----------------------------------------------------------------------

    Result<void> addKey(
        const SecurityKey& key) noexcept;

    Result<void> removeKey(
        const KeyId& id) noexcept;

    [[nodiscard]]
    Result<SecurityKey*> findKey(
        const KeyId& id) noexcept;

    //----------------------------------------------------------------------
    // Session Management
    //----------------------------------------------------------------------

    Result<SecuritySession*> createSession(
        const KeyId& keyId) noexcept;

    Result<void> closeSession(
        std::uint32_t sessionId) noexcept;

    [[nodiscard]]
    Result<SecuritySession*> findSession(
        std::uint32_t sessionId) noexcept;

    //----------------------------------------------------------------------
    // Packet Protection
    //----------------------------------------------------------------------

    Result<void> protect(
        SecuritySession& session,
        SecurityPacket& packet,
        std::uint8_t* payload,
        std::size_t length) noexcept;

    Result<void> unprotect(
        SecuritySession& session,
        SecurityPacket& packet,
        std::uint8_t* payload,
        std::size_t length) noexcept;

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    const SecurityStatistics& statistics() const noexcept
    {
        return m_statistics;
    }

    [[nodiscard]]
    const SecurityConfig& config() const noexcept
    {
        return m_config;
    }

private:

    void expireSessions(
        std::uint32_t currentTime) noexcept;

    void rotateKeys(
        std::uint32_t currentTime) noexcept;

private:

    ICryptoProvider& m_crypto;

    SecurityConfig m_config;

    KeyContainer m_keys;

    SessionContainer m_sessions;

    SecurityStatistics m_statistics;
};

} // namespace LoRaMesh