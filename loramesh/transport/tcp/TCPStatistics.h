/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TCPStatistics.h
 *  Description : TCP Transport Statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {

        struct TCPStatistics
        {
            //-------------------------------------------------------------------------
            // Frame Statistics
            //-------------------------------------------------------------------------

            std::uint64_t txFrames = 0;

            std::uint64_t rxFrames = 0;

            std::uint64_t txBytes = 0;

            std::uint64_t rxBytes = 0;

            //-------------------------------------------------------------------------
            // Connection Statistics
            //-------------------------------------------------------------------------

            std::uint64_t connectCount = 0;

            std::uint64_t disconnectCount = 0;

            std::uint64_t reconnectCount = 0;

            std::uint64_t connectionFailures = 0;

            //-------------------------------------------------------------------------
            // Keep Alive
            //-------------------------------------------------------------------------

            std::uint64_t keepAliveSent = 0;

            std::uint64_t keepAliveReceived = 0;

            std::uint64_t keepAliveTimeouts = 0;

            //-------------------------------------------------------------------------
            // Retry Statistics
            //-------------------------------------------------------------------------

            std::uint64_t retryCount = 0;

            std::uint64_t retryFailures = 0;

            //-------------------------------------------------------------------------
            // Error Statistics
            //-------------------------------------------------------------------------

            std::uint64_t droppedFrames = 0;

            std::uint64_t bufferOverflows = 0;

            std::uint64_t socketErrors = 0;

            std::uint64_t transportErrors = 0;

            //-------------------------------------------------------------------------
            // Link Monitoring
            //-------------------------------------------------------------------------

            std::int32_t lastRTT = 0;

            std::int32_t minimumRTT = 0;

            std::int32_t maximumRTT = 0;

            std::int64_t totalRTT = 0;

            std::uint32_t rttSamples = 0;

            //-------------------------------------------------------------------------
            // Reset
            //-------------------------------------------------------------------------

            void reset() noexcept
            {
                *this = {};
            }

            //-------------------------------------------------------------------------
            // RTT Update
            //-------------------------------------------------------------------------

            void updateRTT(
                std::int32_t rtt) noexcept
            {
                lastRTT = rtt;

                if (rttSamples == 0)
                {
                    minimumRTT = rtt;
                    maximumRTT = rtt;
                }
                else
                {
                    if (rtt < minimumRTT)
                    {
                        minimumRTT = rtt;
                    }

                    if (rtt > maximumRTT)
                    {
                        maximumRTT = rtt;
                    }
                }

                totalRTT += rtt;

                ++rttSamples;
            }

            //-------------------------------------------------------------------------
            // Average RTT
            //-------------------------------------------------------------------------

            [[nodiscard]]
            std::int32_t averageRTT() const noexcept
            {
                if (rttSamples == 0)
                {
                    return 0;
                }

                return static_cast<std::int32_t>(
                    totalRTT /
                    static_cast<std::int64_t>(rttSamples));
            }
        };

    } // namespace Transport
} // namespace LoRaMesh