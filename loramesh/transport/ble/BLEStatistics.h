/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : BLEStatistics.h
 *  Description : BLE transport statistics.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

namespace LoRaMesh
{
    namespace Transport
    {

        struct BLEStatistics
        {
            //--------------------------------------------------------------------------
            // Frame Statistics
            //--------------------------------------------------------------------------

            std::uint64_t txFrames = 0;

            std::uint64_t rxFrames = 0;

            std::uint64_t txBytes = 0;

            std::uint64_t rxBytes = 0;

            //--------------------------------------------------------------------------
            // Connection Statistics
            //--------------------------------------------------------------------------

            std::uint64_t connections = 0;

            std::uint64_t disconnections = 0;

            std::uint64_t advertisingStarts = 0;

            std::uint64_t advertisingStops = 0;

            //--------------------------------------------------------------------------
            // MTU Statistics
            //--------------------------------------------------------------------------

            std::uint64_t mtuChanges = 0;

            std::uint16_t currentMTU = 0;

            std::uint16_t maximumMTU = 0;

            //--------------------------------------------------------------------------
            // Security Statistics
            //--------------------------------------------------------------------------

            std::uint64_t pairingRequests = 0;

            std::uint64_t pairingSuccess = 0;

            std::uint64_t pairingFailures = 0;

            //--------------------------------------------------------------------------
            // Error Statistics
            //--------------------------------------------------------------------------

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

            //--------------------------------------------------------------------------
            // Update MTU
            //--------------------------------------------------------------------------

            void updateMTU(std::uint16_t mtu) noexcept
            {
                currentMTU = mtu;

                if (mtu > maximumMTU)
                {
                    maximumMTU = mtu;
                }

                ++mtuChanges;
            }
        };

    } // namespace Transport
} // namespace LoRaMesh