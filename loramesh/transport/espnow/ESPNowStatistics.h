/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowStatistics.h
 *  Description : ESP-NOW transport statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {

        struct ESPNowStatistics
        {
            //--------------------------------------------------------------------------
            // Frame Statistics
            //--------------------------------------------------------------------------

            std::uint64_t txFrames = 0;

            std::uint64_t rxFrames = 0;

            std::uint64_t txBytes = 0;

            std::uint64_t rxBytes = 0;

            //--------------------------------------------------------------------------
            // Peer Statistics
            //--------------------------------------------------------------------------

            std::uint64_t peersAdded = 0;

            std::uint64_t peersRemoved = 0;

            //--------------------------------------------------------------------------
            // ACK Statistics
            //--------------------------------------------------------------------------

            std::uint64_t ackReceived = 0;

            std::uint64_t ackTimeouts = 0;

            //--------------------------------------------------------------------------
            // Retry Statistics
            //--------------------------------------------------------------------------

            std::uint64_t retries = 0;

            std::uint64_t retryFailures = 0;

            //--------------------------------------------------------------------------
            // Error Statistics
            //--------------------------------------------------------------------------

            std::uint64_t droppedFrames = 0;

            std::uint64_t bufferOverflows = 0;

            std::uint64_t timeouts = 0;

            std::uint64_t transportErrors = 0;

            //--------------------------------------------------------------------------
            // RSSI Statistics
            //--------------------------------------------------------------------------

            std::int16_t lastRSSI = 0;

            std::int16_t minRSSI = 0;

            std::int16_t maxRSSI = 0;

            std::int32_t totalRSSI = 0;

            std::uint32_t rssiSamples = 0;

            //--------------------------------------------------------------------------
            // Reset
            //--------------------------------------------------------------------------

            void reset() noexcept
            {
                *this = {};
            }

            //--------------------------------------------------------------------------
            // Average RSSI
            //--------------------------------------------------------------------------

            [[nodiscard]]
            std::int16_t averageRSSI() const noexcept
            {
                if (rssiSamples == 0)
                {
                    return 0;
                }

                return static_cast<std::int16_t>(
                    totalRSSI /
                    static_cast<std::int32_t>(rssiSamples));
            }

            //--------------------------------------------------------------------------
            // Update RSSI
            //--------------------------------------------------------------------------

            void updateRSSI(std::int16_t rssi) noexcept
            {
                lastRSSI = rssi;

                if (rssiSamples == 0)
                {
                    minRSSI = rssi;
                    maxRSSI = rssi;
                }
                else
                {
                    if (rssi < minRSSI)
                    {
                        minRSSI = rssi;
                    }

                    if (rssi > maxRSSI)
                    {
                        maxRSSI = rssi;
                    }
                }

                totalRSSI += rssi;

                ++rssiSamples;
            }
        };

    } // namespace Transport
} // namespace LoRaMesh