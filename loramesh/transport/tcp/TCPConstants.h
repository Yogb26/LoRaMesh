/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TCPConstants.h
 *  Description : TCP Transport Constants.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {
        namespace TCPConstants
        {

            //=============================================================================
            // IP
            //=============================================================================

            constexpr std::size_t IPv4AddressLength = 4;

            //=============================================================================
            // Port Numbers
            //=============================================================================

            constexpr std::uint16_t MinimumPort = 1;

            constexpr std::uint16_t MaximumPort = 65535;

            constexpr std::uint16_t DefaultPort = 5000;

            //=============================================================================
            // Connection
            //=============================================================================

            constexpr std::uint32_t DefaultConnectTimeout = 5000;

            constexpr std::uint32_t DefaultDisconnectTimeout = 1000;

            constexpr std::uint32_t DefaultReconnectInterval = 3000;

            constexpr std::uint8_t DefaultReconnectAttempts = 5;

            //=============================================================================
            // Keep Alive
            //=============================================================================

            constexpr bool DefaultKeepAliveEnabled = true;

            constexpr std::uint32_t DefaultKeepAliveInterval = 30000;

            constexpr std::uint32_t DefaultKeepAliveTimeout = 5000;

            //=============================================================================
            // Buffers
            //=============================================================================

            constexpr std::size_t DefaultTxBufferSize = 1024;

            constexpr std::size_t DefaultRxBufferSize = 1024;

            constexpr std::size_t MaximumBufferSize = 8192;

            //=============================================================================
            // Frame
            //=============================================================================

            constexpr std::size_t MaximumFrameSize = 4096;

            //=============================================================================
            // Monitoring
            //=============================================================================

            constexpr std::uint32_t StatisticsInterval = 1000;

            constexpr std::uint32_t LinkMonitorInterval = 1000;

            //=============================================================================
            // RTT Thresholds (ms)
            //=============================================================================

            constexpr std::int32_t ExcellentRTT = 20;

            constexpr std::int32_t GoodRTT = 50;

            constexpr std::int32_t FairRTT = 100;

            constexpr std::int32_t PoorRTT = 250;

            //=============================================================================
            // Socket
            //=============================================================================

            constexpr std::size_t SocketBacklog = 5;

            constexpr bool NoDelayEnabled = true;

        } // namespace TCPConstants
    } // namespace Transport
} // namespace LoRaMesh