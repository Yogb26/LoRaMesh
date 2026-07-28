/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowEvents.h
 *  Description : ESP-NOW transport event definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

#include "../core/TransportEvents.h"

namespace LoRaMesh
{
    namespace Transport
    {

        //==============================================================================
        // ESP-NOW Event Type
        //==============================================================================

        enum class ESPNowEventType : std::uint8_t
        {
            None = 0,

            //--------------------------------------------------------------------------
            // Transport
            //--------------------------------------------------------------------------

            Initialized,
            Opened,
            Closed,

            //--------------------------------------------------------------------------
            // Peer
            //--------------------------------------------------------------------------

            PeerAdded,
            PeerRemoved,
            PeerUpdated,

            //--------------------------------------------------------------------------
            // Communication
            //--------------------------------------------------------------------------

            FrameTransmitted,
            FrameReceived,

            SendCompleted,
            ReceiveCompleted,

            AckReceived,
            AckTimeout,

            Retry,

            //--------------------------------------------------------------------------
            // Wi-Fi
            //--------------------------------------------------------------------------

            ChannelChanged,

            RSSIUpdated,

            //--------------------------------------------------------------------------
            // Errors
            //--------------------------------------------------------------------------

            Timeout,

            BufferOverflow,

            DriverError,

            TransportError
        };

        //==============================================================================
        // ESP-NOW Event
        //==============================================================================

        struct ESPNowEvent
        {
            ESPNowEventType type = ESPNowEventType::None;

            std::uint32_t timestamp = 0;

            std::array<std::uint8_t, 6> peerAddress{};

            std::int16_t rssi = 0;

            std::uint8_t channel = 0;

            std::uint32_t value = 0;
        };

    } // namespace Transport
} // namespace LoRaMesh