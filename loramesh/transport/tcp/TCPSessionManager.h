/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TCPSessionManager.h
 *  Description : TCP Session Manager.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "TCPTypes.h"

namespace LoRaMesh
{
    namespace Transport
    {

        class TCPSessionManager
        {
        public:
            TCPSessionManager() = default;

            //--------------------------------------------------------------------------
            // Reset
            //--------------------------------------------------------------------------

            void reset() noexcept
            {
                m_connectionState = TCPConnectionState::Disconnected;
                m_sessionState = TCPSessionState::Idle;

                m_connectedTime = 0;
                m_lastActivity = 0;

                m_reconnectAttempts = 0;
                m_lastReconnect = 0;

                m_keepAliveFailures = 0;
            }

            //--------------------------------------------------------------------------
            // Connection State
            //--------------------------------------------------------------------------

            void setConnectionState(
                TCPConnectionState state) noexcept
            {
                m_connectionState = state;
            }

            [[nodiscard]]
            TCPConnectionState connectionState() const noexcept
            {
                return m_connectionState;
            }

            [[nodiscard]]
            bool isConnected() const noexcept
            {
                return m_connectionState ==
                       TCPConnectionState::Connected;
            }

            [[nodiscard]]
            bool isDisconnected() const noexcept
            {
                return m_connectionState ==
                       TCPConnectionState::Disconnected;
            }

            //--------------------------------------------------------------------------
            // Session State
            //--------------------------------------------------------------------------

            void setSessionState(
                TCPSessionState state) noexcept
            {
                m_sessionState = state;
            }

            [[nodiscard]]
            TCPSessionState sessionState() const noexcept
            {
                return m_sessionState;
            }

            //--------------------------------------------------------------------------
            // Connection Time
            //--------------------------------------------------------------------------

            void setConnectedTime(
                std::uint32_t timestamp) noexcept
            {
                m_connectedTime = timestamp;
            }

            [[nodiscard]]
            std::uint32_t connectedTime() const noexcept
            {
                return m_connectedTime;
            }

            //--------------------------------------------------------------------------
            // Activity
            //--------------------------------------------------------------------------

            void updateActivity(
                std::uint32_t timestamp) noexcept
            {
                m_lastActivity = timestamp;
            }

            [[nodiscard]]
            std::uint32_t lastActivity() const noexcept
            {
                return m_lastActivity;
            }

            [[nodiscard]]
            bool isIdle(
                std::uint32_t now,
                std::uint32_t timeout) const noexcept
            {
                return (now - m_lastActivity) >= timeout;
            }

            //--------------------------------------------------------------------------
            // Reconnect
            //--------------------------------------------------------------------------

            void incrementReconnectAttempt() noexcept
            {
                ++m_reconnectAttempts;
            }

            void resetReconnectAttempts() noexcept
            {
                m_reconnectAttempts = 0;
            }

            [[nodiscard]]
            std::uint8_t reconnectAttempts() const noexcept
            {
                return m_reconnectAttempts;
            }

            void setLastReconnect(
                std::uint32_t timestamp) noexcept
            {
                m_lastReconnect = timestamp;
            }

            [[nodiscard]]
            std::uint32_t lastReconnect() const noexcept
            {
                return m_lastReconnect;
            }

            //--------------------------------------------------------------------------
            // Keep Alive
            //--------------------------------------------------------------------------

            void incrementKeepAliveFailure() noexcept
            {
                ++m_keepAliveFailures;
            }

            void resetKeepAliveFailures() noexcept
            {
                m_keepAliveFailures = 0;
            }

            [[nodiscard]]
            std::uint32_t keepAliveFailures() const noexcept
            {
                return m_keepAliveFailures;
            }

            //--------------------------------------------------------------------------
            // Session Information
            //--------------------------------------------------------------------------

            [[nodiscard]]
            TCPSessionInfo sessionInfo() const noexcept
            {
                TCPSessionInfo info;

                info.connectionState = m_connectionState;
                info.sessionState = m_sessionState;
                info.connectedTime = m_connectedTime;
                info.lastActivity = m_lastActivity;

                return info;
            }

        private:
            TCPConnectionState m_connectionState{
                TCPConnectionState::Disconnected};

            TCPSessionState m_sessionState{
                TCPSessionState::Idle};

            std::uint32_t m_connectedTime{0};

            std::uint32_t m_lastActivity{0};

            std::uint8_t m_reconnectAttempts{0};

            std::uint32_t m_lastReconnect{0};

            std::uint32_t m_keepAliveFailures{0};
        };

    } // namespace Transport
} // namespace LoRaMesh