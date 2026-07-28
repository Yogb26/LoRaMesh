/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowTypes.h
 *  Description : Common ESP-NOW Types.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {

        //=============================================================================
        // Constants
        //=============================================================================

        constexpr std::size_t ESP_NOW_MAC_LENGTH = 6;

        //=============================================================================
        // Type Aliases
        //=============================================================================

        using MACAddress = std::array<std::uint8_t, ESP_NOW_MAC_LENGTH>;

        //=============================================================================
        // Peer State
        //=============================================================================

        enum class ESPNowPeerState : std::uint8_t
        {
            Unknown = 0,
            Disconnected,
            Connected,
            Sleeping
        };

        //=============================================================================
        // Link Quality
        //=============================================================================

        enum class ESPNowLinkQuality : std::uint8_t
        {
            Unknown = 0,
            Excellent,
            Good,
            Fair,
            Poor,
            Lost
        };

        //=============================================================================
        // Retry State
        //=============================================================================

        enum class ESPNowRetryState : std::uint8_t
        {
            Idle = 0,
            Waiting,
            RetryPending,
            Completed,
            Failed
        };

        //=============================================================================
        // Transport State
        //=============================================================================

        enum class ESPNowTransportState : std::uint8_t
        {
            Uninitialized = 0,
            Initialized,
            Open,
            Closed,
            Error
        };

        //=============================================================================
        // Peer Information
        //=============================================================================

        struct ESPNowPeerInfo
        {
            MACAddress address{};

            std::uint8_t channel = 1;

            bool encrypted = false;

            ESPNowPeerState state = ESPNowPeerState::Unknown;

            std::int16_t lastRSSI = 0;

            std::uint32_t lastSeen = 0;
        };

        //=============================================================================
        // Retry Information
        //=============================================================================

        struct ESPNowRetryInfo
        {
            std::uint16_t sequence = 0;

            std::uint8_t retryCount = 0;

            std::uint8_t maxRetries = 0;

            std::uint32_t timestamp = 0;

            std::uint32_t timeout = 0;

            ESPNowRetryState state = ESPNowRetryState::Idle;
        };

    } // namespace Transport
} // namespace LoRaMesh