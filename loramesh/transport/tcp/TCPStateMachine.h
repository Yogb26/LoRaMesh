/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TCPStateMachine.h
 *  Description : TCP Connection State Machine.
 *
 ******************************************************************************/

#pragma once

#include "TCPTypes.h"

namespace LoRaMesh
{
    namespace Transport
    {

        class TCPStateMachine
        {
        public:
            [[nodiscard]]
            static constexpr bool canTransition(
                TCPConnectionState from,
                TCPConnectionState to) noexcept
            {
                switch (from)
                {
                case TCPConnectionState::Disconnected:
                    return to == TCPConnectionState::Connecting;

                case TCPConnectionState::Connecting:
                    return to == TCPConnectionState::Connected ||
                           to == TCPConnectionState::Disconnected ||
                           to == TCPConnectionState::Error;

                case TCPConnectionState::Connected:
                    return to == TCPConnectionState::Disconnecting ||
                           to == TCPConnectionState::Reconnecting ||
                           to == TCPConnectionState::Error;

                case TCPConnectionState::Disconnecting:
                    return to == TCPConnectionState::Disconnected ||
                           to == TCPConnectionState::Error;

                case TCPConnectionState::Reconnecting:
                    return to == TCPConnectionState::Connecting ||
                           to == TCPConnectionState::Disconnected ||
                           to == TCPConnectionState::Error;

                case TCPConnectionState::Error:
                    return to == TCPConnectionState::Disconnected ||
                           to == TCPConnectionState::Connecting;

                default:
                    return false;
                }
            }

            [[nodiscard]]
            static constexpr bool isConnected(
                TCPConnectionState state) noexcept
            {
                return state == TCPConnectionState::Connected;
            }

            [[nodiscard]]
            static constexpr bool isConnecting(
                TCPConnectionState state) noexcept
            {
                return state == TCPConnectionState::Connecting;
            }

            [[nodiscard]]
            static constexpr bool isDisconnected(
                TCPConnectionState state) noexcept
            {
                return state == TCPConnectionState::Disconnected;
            }

            [[nodiscard]]
            static constexpr bool isError(
                TCPConnectionState state) noexcept
            {
                return state == TCPConnectionState::Error;
            }
        };

    } // namespace Transport
} // namespace LoRaMesh