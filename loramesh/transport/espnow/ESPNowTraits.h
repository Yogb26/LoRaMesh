/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowTraits.h
 *  Description : ESP-NOW Transport Traits.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "ESPNowConstants.h"

namespace LoRaMesh
{
    namespace Transport
    {

        struct ESPNowTraits
        {
            //----------------------------------------------------------------------
            // General
            //----------------------------------------------------------------------

            static constexpr const char *Name = "ESP-NOW";

            static constexpr bool IsWireless = true;

            static constexpr bool IsConnectionOriented = false;

            //----------------------------------------------------------------------
            // Transport Capabilities
            //----------------------------------------------------------------------

            static constexpr bool SupportsBroadcast = true;

            static constexpr bool SupportsUnicast = true;

            static constexpr bool SupportsMulticast = false;

            static constexpr bool SupportsFragmentation = false;

            static constexpr bool SupportsAcknowledgement = true;

            static constexpr bool SupportsRetry = true;

            static constexpr bool SupportsRSSI = true;

            static constexpr bool SupportsEncryption = true;

            static constexpr bool SupportsPeerManagement = true;

            static constexpr bool SupportsChannelSelection = true;

            static constexpr bool SupportsPowerSave = false;

            //----------------------------------------------------------------------
            // Mesh Capabilities
            //----------------------------------------------------------------------

            static constexpr bool SupportsRouting = false;

            static constexpr bool SupportsMultiHop = false;

            static constexpr bool SupportsNeighborDiscovery = false;

            //----------------------------------------------------------------------
            // Compile-Time Limits
            //----------------------------------------------------------------------

            static constexpr std::size_t MaximumPayloadSize =
                ESPNowConstants::MaximumPayloadSize;

            static constexpr std::size_t MaximumFrameSize =
                ESPNowConstants::MaximumFrameSize;

            static constexpr std::size_t MaximumPeers =
                ESPNowConstants::MaximumPeers;

            static constexpr std::uint8_t DefaultChannel =
                ESPNowConstants::DefaultChannel;

            static constexpr std::uint8_t MaximumRetries =
                ESPNowConstants::DefaultRetryCount;

            //----------------------------------------------------------------------
            // Helper Functions
            //----------------------------------------------------------------------

            [[nodiscard]]
            static constexpr bool isReliable() noexcept
            {
                return SupportsAcknowledgement &&
                       SupportsRetry;
            }

            [[nodiscard]]
            static constexpr bool supportsMesh() noexcept
            {
                return SupportsRouting ||
                       SupportsMultiHop;
            }

            [[nodiscard]]
            static constexpr bool supportsSecurity() noexcept
            {
                return SupportsEncryption;
            }
        };

    } // namespace Transport
} // namespace LoRaMesh