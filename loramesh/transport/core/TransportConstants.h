/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TransportConstants.h
 *  Description : Common transport constants.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

namespace LoRaMesh
{
    namespace TransportConstants
    {

        //==============================================================================
        // Queue Configuration
        //==============================================================================

        /// Default transmit queue size.
        inline constexpr std::size_t DefaultTransmitQueueSize = 8;

        /// Default receive queue size.
        inline constexpr std::size_t DefaultReceiveQueueSize = 8;

        /// Maximum supported queue size.
        inline constexpr std::size_t MaximumQueueSize = 64;

        //==============================================================================
        // Buffer Configuration
        //==============================================================================

        /// Default transport buffer size.
        inline constexpr std::size_t DefaultBufferSize = 512;

        /// Maximum transport buffer size.
        inline constexpr std::size_t MaximumBufferSize = 4096;

        //==============================================================================
        // Packet Configuration
        //==============================================================================

        /// Default packet size.
        inline constexpr std::size_t DefaultPacketSize = 256;

        /// Default payload size.
        inline constexpr std::size_t DefaultPayloadSize = 240;

        /// Maximum packet size supported by SDK.
        inline constexpr std::size_t MaximumPacketSize = 4096;

        //==============================================================================
        // Retry
        //==============================================================================

        /// Default retry attempts.
        inline constexpr std::uint8_t DefaultRetryCount = 3;

        /// Unlimited retries.
        inline constexpr std::uint8_t UnlimitedRetries = 0xFF;

        /// Default retry timeout.
        inline constexpr std::uint32_t DefaultRetryTimeout = 100;

        //==============================================================================
        // Timeout
        //==============================================================================

        /// Default initialization timeout.
        inline constexpr std::uint32_t DefaultInitializationTimeout = 5000;

        /// Default transmit timeout.
        inline constexpr std::uint32_t DefaultTransmitTimeout = 1000;

        /// Default receive timeout.
        inline constexpr std::uint32_t DefaultReceiveTimeout = 1000;

        /// Default acknowledgement timeout.
        inline constexpr std::uint32_t DefaultAcknowledgementTimeout = 300;

        //==============================================================================
        // Link Quality
        //==============================================================================

        /// Invalid RSSI.
        inline constexpr std::int16_t InvalidRSSI =
            std::numeric_limits<std::int16_t>::min();

        /// Invalid SNR.
        inline constexpr std::int16_t InvalidSNR =
            std::numeric_limits<std::int16_t>::min();

        /// Invalid LQI.
        inline constexpr std::uint8_t InvalidLQI = 0;

        //==============================================================================
        // Addressing
        //==============================================================================

        /// Invalid transport address.
        inline constexpr std::uint32_t InvalidAddress = 0;

        /// Broadcast transport address.
        inline constexpr std::uint32_t BroadcastAddress = 0xFFFFFFFFUL;

        //==============================================================================
        // Polling
        //==============================================================================

        /// Default transport polling interval.
        inline constexpr std::uint32_t DefaultPollInterval = 10;

        //==============================================================================
        // Statistics
        //==============================================================================

        /// Statistics averaging window.
        inline constexpr std::size_t StatisticsWindow = 16;

        //==============================================================================
        // Version
        //==============================================================================

        inline constexpr std::uint16_t TransportCoreVersionMajor = 1;

        inline constexpr std::uint16_t TransportCoreVersionMinor = 0;

        inline constexpr std::uint16_t TransportCoreVersionPatch = 0;

    } // namespace TransportConstants
} // namespace LoRaMesh