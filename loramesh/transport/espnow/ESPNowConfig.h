/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowConfig.h
 *  Description : Configuration for ESP-NOW transport layer.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {

        struct ESPNowConfig
        {
            //--------------------------------------------------------------------------
            // Peer
            //--------------------------------------------------------------------------

            std::array<std::uint8_t, 6> peerAddress{};

            bool broadcastEnabled = false;

            //--------------------------------------------------------------------------
            // Wi-Fi
            //--------------------------------------------------------------------------

            std::uint8_t wifiChannel = 1;

            bool encryptionEnabled = false;

            std::uint8_t primaryMasterKey[16]{};

            std::uint8_t localMasterKey[16]{};

            //--------------------------------------------------------------------------
            // Timeouts (milliseconds)
            //--------------------------------------------------------------------------

            std::uint32_t sendTimeout = 1000;

            std::uint32_t receiveTimeout = 1000;

            std::uint32_t ackTimeout = 500;

            //--------------------------------------------------------------------------
            // Retry
            //--------------------------------------------------------------------------

            std::uint8_t maxRetries = 3;

            //--------------------------------------------------------------------------
            // Frame Buffers
            //--------------------------------------------------------------------------

            std::size_t txBufferSize = 512;

            std::size_t rxBufferSize = 512;

            //--------------------------------------------------------------------------
            // Validation
            //--------------------------------------------------------------------------

            [[nodiscard]]
            constexpr bool isValid() const noexcept
            {
                return (txBufferSize > 0U) &&
                       (rxBufferSize > 0U) &&
                       (wifiChannel >= 1U) &&
                       (wifiChannel <= 14U) &&
                       (maxRetries <= 10U);
            }
        };

    } // namespace Transport
} // namespace LoRaMesh