/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowPeerManager.h
 *  Description : ESP-NOW Peer Management.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include <loramesh/base/FixedVector.h>
#include <loramesh/base/Result.h>

namespace LoRaMesh
{
    namespace Transport
    {

        struct ESPNowPeer
        {
            std::array<std::uint8_t, 6> macAddress{};

            std::uint8_t channel = 1;

            bool encrypted = false;

            bool active = false;

            std::int16_t lastRSSI = 0;

            std::uint32_t lastSeen = 0;
        };

        template <std::size_t MaxPeers = 16>
        class ESPNowPeerManager
        {
        public:
            using PeerList = Base::FixedVector<ESPNowPeer, MaxPeers>;

            ESPNowPeerManager() = default;

            //--------------------------------------------------------------------------
            // Reset
            //--------------------------------------------------------------------------

            void reset() noexcept
            {
                m_peers.clear();
            }

            //--------------------------------------------------------------------------
            // Add Peer
            //--------------------------------------------------------------------------

            [[nodiscard]]
            Result<void> addPeer(
                const ESPNowPeer &peer)
            {
                if (m_peers.full())
                {
                    return ResultError::BufferFull;
                }

                m_peers.push_back(peer);

                return {};
            }

            //--------------------------------------------------------------------------
            // Remove Peer
            //--------------------------------------------------------------------------

            [[nodiscard]]
            Result<void> removePeer(
                const std::array<std::uint8_t, 6> &mac)
            {
                for (std::size_t i = 0; i < m_peers.size(); ++i)
                {
                    if (m_peers[i].macAddress == mac)
                    {
                        m_peers.erase(i);

                        return {};
                    }
                }

                return ResultError::NotFound;
            }

            //--------------------------------------------------------------------------
            // Find Peer
            //--------------------------------------------------------------------------

            [[nodiscard]]
            ESPNowPeer *findPeer(
                const std::array<std::uint8_t, 6> &mac) noexcept
            {
                for (auto &peer : m_peers)
                {
                    if (peer.macAddress == mac)
                    {
                        return &peer;
                    }
                }

                return nullptr;
            }

            [[nodiscard]]
            const ESPNowPeer *findPeer(
                const std::array<std::uint8_t, 6> &mac) const noexcept
            {
                for (const auto &peer : m_peers)
                {
                    if (peer.macAddress == mac)
                    {
                        return &peer;
                    }
                }

                return nullptr;
            }

            //--------------------------------------------------------------------------
            // Access
            //--------------------------------------------------------------------------

            [[nodiscard]]
            PeerList &peers() noexcept
            {
                return m_peers;
            }

            [[nodiscard]]
            const PeerList &peers() const noexcept
            {
                return m_peers;
            }

            [[nodiscard]]
            std::size_t size() const noexcept
            {
                return m_peers.size();
            }

            [[nodiscard]]
            bool empty() const noexcept
            {
                return m_peers.empty();
            }

        private:
            PeerList m_peers;
        };

    } // namespace Transport
} // namespace LoRaMesh