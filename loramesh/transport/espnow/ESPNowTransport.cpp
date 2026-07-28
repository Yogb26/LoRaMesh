/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : ESPNowTransport.cpp
 *  Description : ESP-NOW Transport Implementation
 *
 ******************************************************************************/

#include "ESPNowTransport.h"

#include "../../frame/FrameEncoder.h"
#include "../../frame/FrameDecoder.h"

namespace LoRaMesh
{
    namespace Transport
    {

        //=============================================================================
        // Constructor
        //=============================================================================

        ESPNowTransport::ESPNowTransport(
            Drivers::ESPNowDriver &driver)
            : m_driver(driver)
        {
        }

        //=============================================================================
        // Initialize
        //=============================================================================

        Result<void> ESPNowTransport::initialize(
            const ESPNowConfig &config)
        {
            if (!config.isValid())
            {
                return TransportError::InvalidConfiguration;
            }

            if (m_initialized)
            {
                return {};
            }

            m_config = config;

            //---------------------------------------------------------
            // Reset Runtime Statistics
            //---------------------------------------------------------

            m_statistics.reset();

            //---------------------------------------------------------
            // Initialize Driver
            //---------------------------------------------------------

            auto result = m_driver.initialize();

            if (!result)
            {
                ++m_statistics.transportErrors;
                return result;
            }

            //---------------------------------------------------------
            // Configure Driver
            //---------------------------------------------------------

            result = m_driver.configure(config);

            if (!result)
            {
                ++m_statistics.transportErrors;
                return result;
            }

            //---------------------------------------------------------
            // Ready
            //---------------------------------------------------------

            m_initialized = true;
            m_open = false;

            notify(ESPNowEventType::Initialized);

            return {};
        }

        //=============================================================================
        // Open Transport
        //=============================================================================

        Result<void> ESPNowTransport::open()
        {
            if (!m_initialized)
            {
                return TransportError::NotInitialized;
            }

            if (m_open)
            {
                return {};
            }

            auto result = m_driver.open();

            if (!result)
            {
                ++m_statistics.transportErrors;
                return result;
            }

            m_open = true;

            notify(ESPNowEventType::Opened);

            return {};
        }

        //=============================================================================
        // Close Transport
        //=============================================================================

        Result<void> ESPNowTransport::close()
        {
            if (!m_initialized)
            {
                return {};
            }

            if (!m_open)
            {
                return {};
            }

            auto result = m_driver.close();

            if (!result)
            {
                ++m_statistics.transportErrors;
                return result;
            }

            m_open = false;

            notify(ESPNowEventType::Closed);

            return {};
        }

        //=============================================================================
        // Send Frame
        //=============================================================================

        Result<void> ESPNowTransport::send(
            const Frame::Frame &frame)
        {
            if (!m_initialized)
            {
                return TransportError::NotInitialized;
            }

            if (!m_open)
            {
                return TransportError::NotOpen;
            }

            std::uint8_t buffer[512];

            std::size_t length = sizeof(buffer);

            auto result = m_encoder.encode(
                frame,
                buffer,
                length);

            if (!result)
            {
                ++m_statistics.transportErrors;
                return result;
            }

            result = sendEncodedFrame(
                buffer,
                length);

            if (!result)
            {
                ++m_statistics.transportErrors;
                return result;
            }

            updateTxStatistics(length);

            notify(ESPNowEventType::FrameTransmitted);

            return {};
        }

        //=============================================================================
        // Send Encoded Frame
        //=============================================================================

        Result<void> ESPNowTransport::sendEncodedFrame(
            const std::uint8_t *data,
            std::size_t length)
        {
            if (data == nullptr || length == 0)
            {
                return TransportError::InvalidParameter;
            }

            std::uint8_t attempt = 0;

            while (attempt <= m_config.maxRetries)
            {
                auto result = m_driver.write(
                    data,
                    length);

                if (result)
                {
                    return {};
                }

                ++attempt;
                ++m_statistics.retries;
            }

            ++m_statistics.retryFailures;

            return TransportError::TransmitFailed;
        }

        //=============================================================================
        // Receive Frame
        //=============================================================================

        Result<void> ESPNowTransport::receive(
            Frame::Frame &frame)
        {
            if (!m_initialized)
            {
                return TransportError::NotInitialized;
            }

            if (!m_open)
            {
                return TransportError::NotOpen;
            }

            std::uint8_t buffer[512];

            std::size_t length = sizeof(buffer);

            auto result = receiveEncodedFrame(
                buffer,
                length);

            if (!result)
            {
                return result;
            }

            result = m_decoder.decode(
                buffer,
                length,
                frame);

            if (!result)
            {
                ++m_statistics.transportErrors;
                ++m_statistics.droppedFrames;

                return result;
            }

            updateRxStatistics(length);

            notify(ESPNowEventType::FrameReceived);

            return {};
        }

        //=============================================================================
        // Receive Encoded Frame
        //=============================================================================

        Result<void> ESPNowTransport::receiveEncodedFrame(
            std::uint8_t *buffer,
            std::size_t &length)
        {
            if (buffer == nullptr || length == 0)
            {
                return TransportError::InvalidParameter;
            }

            auto result = m_driver.read(
                buffer,
                length);

            if (!result)
            {
                return result;
            }

            std::int16_t rssi = 0;

            if (m_driver.getRSSI(rssi))
            {
                m_statistics.updateRSSI(rssi);

                notify(ESPNowEventType::RSSIUpdated);
            }

            return {};
        }

        //=============================================================================
        // Process
        //=============================================================================

        void ESPNowTransport::process()
        {
            if (!m_initialized)
            {
                return;
            }

            m_driver.process();

            //---------------------------------------------------------
            // Future:
            //
            // - Peer discovery
            // - Peer timeout
            // - Retry scheduler
            // - ACK timeout
            // - Event dispatcher
            //---------------------------------------------------------
        }

        //=============================================================================
        // State
        //=============================================================================

        bool ESPNowTransport::isOpen() const noexcept
        {
            return m_open;
        }

        bool ESPNowTransport::isInitialized() const noexcept
        {
            return m_initialized;
        }

        //=============================================================================
        // Statistics
        //=============================================================================

        const ESPNowStatistics &
        ESPNowTransport::statistics() const noexcept
        {
            return m_statistics;
        }

        //=============================================================================
        // Update TX Statistics
        //=============================================================================

        void ESPNowTransport::updateTxStatistics(
            std::size_t bytes) noexcept
        {
            ++m_statistics.txFrames;

            m_statistics.txBytes += bytes;
        }

        //=============================================================================
        // Update RX Statistics
        //=============================================================================

        void ESPNowTransport::updateRxStatistics(
            std::size_t bytes) noexcept
        {
            ++m_statistics.rxFrames;

            m_statistics.rxBytes += bytes;
        }

        //=============================================================================
        // Notify Event
        //=============================================================================

        void ESPNowTransport::notify(
            ESPNowEventType type)
        {
            ESPNowEvent event;

            event.type = type;

            // Future:
            // TransportBase::notifyObservers(event);
        }

    } // namespace Transport
} // namespace LoRaMesh