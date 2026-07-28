/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityCrypto.h
 *  Description : Cryptographic provider interface.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../error/Result.h"

#include "SecurityKeys.h"
#include "SecurityNonce.h"
#include "SecurityTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Constants
//==============================================================================

inline constexpr std::size_t AuthenticationTagSize = 16;

struct AuthenticationTag
{
    std::uint8_t data[AuthenticationTagSize]{};

    void clear() noexcept
    {
        for (auto& b : data)
        {
            b = 0;
        }
    }
};

//==============================================================================
// Cryptographic Provider
//==============================================================================

class ICryptoProvider
{
public:

    virtual ~ICryptoProvider() = default;

    //----------------------------------------------------------------------
    // Lifecycle
    //----------------------------------------------------------------------

    virtual Result<void> initialize() noexcept = 0;

    virtual void shutdown() noexcept = 0;

    //----------------------------------------------------------------------
    // Random
    //----------------------------------------------------------------------

    virtual Result<void> randomBytes(
        std::uint8_t* buffer,
        std::size_t length) noexcept = 0;

    //----------------------------------------------------------------------
    // Encryption
    //----------------------------------------------------------------------

    virtual Result<void> encrypt(
        const SecurityKey& key,
        const SecurityNonce& nonce,
        const std::uint8_t* plaintext,
        std::size_t length,
        std::uint8_t* ciphertext) noexcept = 0;

    virtual Result<void> decrypt(
        const SecurityKey& key,
        const SecurityNonce& nonce,
        const std::uint8_t* ciphertext,
        std::size_t length,
        std::uint8_t* plaintext) noexcept = 0;

    //----------------------------------------------------------------------
    // Authentication
    //----------------------------------------------------------------------

    virtual Result<AuthenticationTag> authenticate(
        const SecurityKey& key,
        const std::uint8_t* data,
        std::size_t length) noexcept = 0;

    virtual Result<bool> verify(
        const SecurityKey& key,
        const std::uint8_t* data,
        std::size_t length,
        const AuthenticationTag& tag) noexcept = 0;

    //----------------------------------------------------------------------
    // AEAD
    //----------------------------------------------------------------------

    virtual Result<AuthenticationTag> encryptAuthenticated(
        const SecurityKey& key,
        const SecurityNonce& nonce,
        const std::uint8_t* plaintext,
        std::size_t length,
        std::uint8_t* ciphertext) noexcept = 0;

    virtual Result<void> decryptAuthenticated(
        const SecurityKey& key,
        const SecurityNonce& nonce,
        const std::uint8_t* ciphertext,
        std::size_t length,
        const AuthenticationTag& tag,
        std::uint8_t* plaintext) noexcept = 0;
};

} // namespace LoRaMesh