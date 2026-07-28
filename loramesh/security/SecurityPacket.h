/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SecurityPacket.h
 *  Description : Security packet definitions.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "SecurityCrypto.h"
#include "SecurityKeys.h"
#include "SecurityNonce.h"
#include "SecurityTypes.h"

namespace LoRaMesh
{

//==============================================================================
// Constants
//==============================================================================

inline constexpr std::size_t MaxAdditionalDataSize = 32;

//==============================================================================
// Additional Authenticated Data (AAD)
//==============================================================================

struct AdditionalAuthenticatedData
{
    std::array<std::uint8_t, MaxAdditionalDataSize> data{};

    std::size_t length = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return length <= MaxAdditionalDataSize;
    }

    void clear() noexcept
    {
        data.fill(0);
        length = 0;
    }
};

//==============================================================================
// Security Packet Header
//==============================================================================

struct SecurityHeader
{
    SecurityMode mode = SecurityMode::None;

    EncryptionAlgorithm encryption =
        EncryptionAlgorithm::None;

    AuthenticationAlgorithm authentication =
        AuthenticationAlgorithm::None;

    KeyId keyId;

    SecurityNonce nonce;

    PacketSecurity protection =
        PacketSecurity::None;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            keyId.valid() &&
            nonce.valid();
    }

    void clear() noexcept
    {
        *this = {};
    }
};

//==============================================================================
// Security Packet
//==============================================================================

struct SecurityPacket
{
    SecurityHeader header;

    AuthenticationTag tag;

    AdditionalAuthenticatedData aad;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return header.valid();
    }

    void clear() noexcept
    {
        header.clear();
        tag.clear();
        aad.clear();
    }
};

} // namespace LoRaMesh