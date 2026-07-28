/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : LinkMonitor.h
 *  Description : Generic transport link monitor.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

namespace LoRaMesh
{

    //==============================================================================
    // Link Statistics
    //==============================================================================

    struct LinkStatistics
    {
        /// Current metric value.
        std::int32_t current = 0;

        /// Average metric value.
        std::int32_t average = 0;

        /// Best observed value.
        std::int32_t maximum =
            std::numeric_limits<std::int32_t>::min();

        /// Worst observed value.
        std::int32_t minimum =
            std::numeric_limits<std::int32_t>::max();

        /// Number of samples.
        std::uint32_t samples = 0;

        constexpr void reset() noexcept
        {
            current = 0;
            average = 0;

            maximum =
                std::numeric_limits<std::int32_t>::min();

            minimum =
                std::numeric_limits<std::int32_t>::max();

            samples = 0;
        }
    };

    //==============================================================================
    // Link Monitor
    //==============================================================================

    template <typename Metric = std::int32_t>
    class LinkMonitor
    {
    public:
        constexpr LinkMonitor() noexcept = default;

        //----------------------------------------------------------------------
        // Reset
        //----------------------------------------------------------------------

        void reset() noexcept
        {
            m_statistics.reset();
        }

        //----------------------------------------------------------------------
        // Update
        //----------------------------------------------------------------------

        void update(
            Metric value) noexcept
        {
            m_statistics.current = value;

            if (m_statistics.samples == 0)
            {
                m_statistics.average = value;
                m_statistics.maximum = value;
                m_statistics.minimum = value;
            }
            else
            {
                if (value > m_statistics.maximum)
                    m_statistics.maximum = value;

                if (value < m_statistics.minimum)
                    m_statistics.minimum = value;

                m_statistics.average =
                    ((m_statistics.average *
                      m_statistics.samples) +
                     value) /
                    (m_statistics.samples + 1);
            }

            ++m_statistics.samples;
        }

        //----------------------------------------------------------------------
        // Accessors
        //----------------------------------------------------------------------

        [[nodiscard]]
        Metric current() const noexcept
        {
            return static_cast<Metric>(m_statistics.current);
        }

        [[nodiscard]]
        Metric average() const noexcept
        {
            return static_cast<Metric>(m_statistics.average);
        }

        [[nodiscard]]
        Metric maximum() const noexcept
        {
            return static_cast<Metric>(m_statistics.maximum);
        }

        [[nodiscard]]
        Metric minimum() const noexcept
        {
            return static_cast<Metric>(m_statistics.minimum);
        }

        [[nodiscard]]
        std::uint32_t samples() const noexcept
        {
            return m_statistics.samples;
        }

        [[nodiscard]]
        const LinkStatistics &
        statistics() const noexcept
        {
            return m_statistics;
        }

    private:
        LinkStatistics m_statistics;
    };

} // namespace LoRaMesh