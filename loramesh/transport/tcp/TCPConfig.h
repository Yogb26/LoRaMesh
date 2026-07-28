/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TCPConfig.h
 *  Description : TCP Transport Configuration.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "TCPConstants.h"
#include "TCPTypes.h"

namespace LoRaMesh
{
    namespace Transport
    {

        struct TCPConfig
        {
            //-------------------------------------------------------------------------
            // Remote Endpoint
            //-------------------------------------------------------------------------

            TCPEndPoint remoteEndPoint;

            //-------------------------------------------------------------------------
            // Local Endpoint (Optional)
            //-------------------------------------------------------------------------

            TCPPort localPort = 0;

            //-------------------------------------------------------------------------
            // Connection
            //-------------------------------------------------------------------------

            bool autoConnect = true;

            bool autoReconnect = true;

            std::uint8_t reconnectAttempts =
                TCPConstants::DefaultReconnectAttempts;

            std::uint32_t reconnectInterval =
                TCPConstants::DefaultReconnectInterval;

            std::uint32_t connectTimeout =
                TCPConstants::DefaultConnectTimeout;

            std::uint32_t disconnectTimeout =
                TCPConstants::DefaultDisconnectTimeout;

            //-------------------------------------------------------------------------
            // Keep Alive
            //-------------------------------------------------------------------------

            bool keepAliveEnabled =
                TCPConstants::DefaultKeepAliveEnabled;

            std::uint32_t keepAliveInterval =
                TCPConstants::DefaultKeepAliveInterval;

            std::uint32_t keepAliveTimeout =
                TCPConstants::DefaultKeepAliveTimeout;

            //-------------------------------------------------------------------------
            // Socket Options
            //-------------------------------------------------------------------------

            bool noDelay =
                TCPConstants::NoDelayEnabled;

            //-------------------------------------------------------------------------
            // Buffers
            //-------------------------------------------------------------------------

            std::size_t txBufferSize =
                TCPConstants::DefaultTxBufferSize;

            std::size_t rxBufferSize =
                TCPConstants::DefaultRxBufferSize;

            //-------------------------------------------------------------------------
            // Validation
            //-------------------------------------------------------------------------

            [[nodiscard]]
            constexpr bool isValid() const noexcept
            {
                return remoteEndPoint.port >= TCPConstants::MinimumPort &&
                       remoteEndPoint.port <= TCPConstants::MaximumPort &&
                       txBufferSize > 0 &&
                       rxBufferSize > 0 &&
                       txBufferSize <= TCPConstants::MaximumBufferSize &&
                       rxBufferSize <= TCPConstants::MaximumBufferSize &&
                       connectTimeout > 0 &&
                       reconnectAttempts <= TCPConstants::DefaultReconnectAttempts;
            }
        };

    } // namespace Transport
} // namespace LoRaMesh