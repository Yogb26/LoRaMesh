/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowConstants.h
 *  Description : ESP-NOW Transport Constants.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {
        namespace ESPNowConstants
        {

            //=============================================================================
            // Protocol
            //=============================================================================

            constexpr std::uint8_t ProtocolVersion = 1;

            //=============================================================================
            // MAC Address
            //=============================================================================

            constexpr std::size_t MACAddressLength = 6;

            //=============================================================================
            // Wi-Fi Channel
            //=============================================================================

            constexpr std::uint8_t DefaultChannel = 1;

            constexpr std::uint8_t MinimumChannel = 1;

            constexpr std::uint8_t MaximumChannel = 14;

            //=============================================================================
            // Peer Limits
            //=============================================================================

            constexpr std::size_t DefaultMaxPeers = 16;

            constexpr std::size_t MaximumPeers = 20;

            //=============================================================================
            // Payload
            //=============================================================================

            constexpr std::size_t MaximumPayloadSize = 250;

            constexpr std::size_t MaximumFrameSize = 256;

            //=============================================================================
            // Retry
            //=============================================================================

            constexpr std::uint8_t DefaultRetryCount = 3;

            constexpr std::uint32_t DefaultRetryTimeout = 200;

            constexpr std::uint32_t MinimumRetryTimeout = 20;

            constexpr std::uint32_t MaximumRetryTimeout = 5000;

            //=============================================================================
            // ACK
            //=============================================================================

            constexpr std::uint32_t DefaultAckTimeout = 100;

            constexpr std::uint32_t MinimumAckTimeout = 20;

            constexpr std::uint32_t MaximumAckTimeout = 3000;

            //=============================================================================
            // Receive
            //=============================================================================

            constexpr std::uint32_t DefaultReceiveTimeout = 500;

            //=============================================================================
            // Buffers
            //=============================================================================

            constexpr std::size_t DefaultTxBufferSize = 256;

            constexpr std::size_t DefaultRxBufferSize = 256;

            //=============================================================================
            // RSSI Thresholds (dBm)
            //=============================================================================

            constexpr std::int16_t ExcellentRSSI = -50;

            constexpr std::int16_t GoodRSSI = -65;

            constexpr std::int16_t FairRSSI = -75;

            constexpr std::int16_t PoorRSSI = -90;

            //=============================================================================
            // Link Monitoring
            //=============================================================================

            constexpr std::uint32_t LinkTimeout = 30000;

            constexpr std::uint32_t PeerDiscoveryInterval = 5000;

            constexpr std::uint32_t StatisticsInterval = 1000;

            //=============================================================================
            // Broadcast
            //=============================================================================

            constexpr std::uint8_t BroadcastMAC[MACAddressLength] =
                {
                    0xFF,
                    0xFF,
                    0xFF,
                    0xFF,
                    0xFF,
                    0xFF};

        } // namespace ESPNowConstants
    } // namespace Transport
} // namespace LoRaMesh