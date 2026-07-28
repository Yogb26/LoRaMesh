/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Events.h
 *  Description : E22 transport event definitions.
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
        // E22 Event Type
        //==============================================================================

        enum class E22EventType : std::uint8_t
        {
            None = 0,

            //--------------------------------------------------------------------------
            // Transport
            //--------------------------------------------------------------------------

            Initialized,
            Opened,
            Closed,

            //--------------------------------------------------------------------------
            // Communication
            //--------------------------------------------------------------------------

            FrameTransmitted,
            FrameReceived,

            AckReceived,
            AckTimeout,

            Retry,

            //--------------------------------------------------------------------------
            // Radio
            //--------------------------------------------------------------------------

            RSSIUpdated,

            ChannelChanged,

            AddressChanged,

            //--------------------------------------------------------------------------
            // Errors
            //--------------------------------------------------------------------------

            Timeout,

            CRCError,

            BufferOverflow,

            DriverError,

            TransportError
        };

        //==============================================================================
        // E22 Event
        //==============================================================================

        struct E22Event
        {
            E22EventType type = E22EventType::None;

            std::uint32_t timestamp = 0;

            std::int16_t rssi = 0;

            std::uint16_t address = 0;

            std::uint8_t channel = 0;

            std::uint32_t value = 0;
        };

    } // namespace Transport
} // namespace LoRaMesh