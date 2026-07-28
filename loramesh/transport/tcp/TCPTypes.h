/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TCPTypes.h
 *  Description : Common TCP Transport Types.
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
        // IP Address
        //=============================================================================

        using IPv4Address = std::array<std::uint8_t, 4>;

        //=============================================================================
        // Port
        //=============================================================================

        using TCPPort = std::uint16_t;

        //=============================================================================
        // Connection State
        //=============================================================================

        enum class TCPConnectionState : std::uint8_t
        {
            Disconnected = 0,

            Connecting,

            Connected,

            Disconnecting,

            Reconnecting,

            Error
        };

        //=============================================================================
        // Session State
        //=============================================================================

        enum class TCPSessionState : std::uint8_t
        {
            Idle = 0,

            Opening,

            Active,

            Closing,

            Closed
        };

        //=============================================================================
        // Link Quality
        //=============================================================================

        enum class TCPLinkQuality : std::uint8_t
        {
            Unknown = 0,

            Excellent,

            Good,

            Fair,

            Poor
        };

        //=============================================================================
        // Endpoint
        //=============================================================================

        struct TCPEndPoint
        {
            IPv4Address address{};

            TCPPort port = 0;
        };

        //=============================================================================
        // Session Information
        //=============================================================================

        struct TCPSessionInfo
        {
            TCPEndPoint remote;

            TCPConnectionState connectionState =
                TCPConnectionState::Disconnected;

            TCPSessionState sessionState =
                TCPSessionState::Idle;

            std::uint32_t connectedTime = 0;

            std::uint32_t lastActivity = 0;

            bool authenticated = false;
        };

        //=============================================================================
        // Connection Statistics
        //=============================================================================

        struct TCPConnectionInfo
        {
            std::uint32_t reconnectCount = 0;

            std::uint32_t lastReconnect = 0;

            std::uint32_t keepAliveFailures = 0;

            std::int32_t roundTripTime = 0;

            TCPLinkQuality quality =
                TCPLinkQuality::Unknown;
        };

    } // namespace Transport
} // namespace LoRaMesh