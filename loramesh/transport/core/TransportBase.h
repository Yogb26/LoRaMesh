/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TransportBase.h
 *  Description : Base class for all transport implementations.
 *
 ******************************************************************************/

#pragma once

#include "ITransport.h"
#include "TransportStatistics.h"
#include "TransportEvents.h"

namespace LoRaMesh
{
    namespace Transport
    {

        class TransportBase : public ITransport
        {
        public:
            TransportBase() = default;

            virtual ~TransportBase() = default;

            //----------------------------------------------------------------------
            // Statistics
            //----------------------------------------------------------------------

            [[nodiscard]]
            const TransportStatistics &statistics() const noexcept
            {
                return m_statistics;
            }

            void resetStatistics() noexcept
            {
                m_statistics.reset();
            }

        protected:
            //----------------------------------------------------------------------
            // Statistics Helpers
            //----------------------------------------------------------------------

            void incrementTxFrames() noexcept
            {
                ++m_statistics.txFrames;
            }

            void incrementRxFrames() noexcept
            {
                ++m_statistics.rxFrames;
            }

            void incrementTxBytes(std::size_t bytes) noexcept
            {
                m_statistics.txBytes += bytes;
            }

            void incrementRxBytes(std::size_t bytes) noexcept
            {
                m_statistics.rxBytes += bytes;
            }

            void incrementErrors() noexcept
            {
                ++m_statistics.errors;
            }

            void incrementCRCErrors() noexcept
            {
                ++m_statistics.crcErrors;
            }

            void incrementDroppedFrames() noexcept
            {
                ++m_statistics.droppedFrames;
            }

        protected:
            TransportStatistics m_statistics;
        };

    } // namespace Transport
} // namespace LoRaMesh