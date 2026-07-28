/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : BLETransport.cpp
 *  Description : BLE Transport Implementation
 *
 ******************************************************************************/

#include "BLETransport.h"

#include "../../frame/FrameEncoder.h"
#include "../../frame/FrameDecoder.h"

namespace LoRaMesh
{
    namespace Transport
    {

        //=============================================================================
        // Constructor
        //=============================================================================

        BLETransport::BLETransport(
            Drivers::BLEDriver &driver)
            : m_driver(driver)
        {
        }

        //=============================================================================
        // Initialize
        //=============================================================================

        Result<void> BLETransport::initialize(
            const BLEConfig &config)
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

            notify(BLEEventType::Initialized);

            return {};
        }

        //=============================================================================
        // Open Transport
        //=============================================================================

        Result<void> BLETransport::open()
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

            ++m_statistics.advertisingStarts;

            notify(BLEEventType::Opened);
            notify(BLEEventType::AdvertisingStarted);

            return {};
        }

        //=============================================================================
        // Close Transport
        //=============================================================================

        Result<void> BLETransport::close()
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

            ++m_statistics.advertisingStops;

            notify(BLEEventType::AdvertisingStopped);
            notify(BLEEventType::Closed);

            return {};
        }

        //=============================================================================
        // Send Frame
        //=============================================================================

        Result<void> BLETransport::send(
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

            notify(BLEEventType::FrameTransmitted);

            return {};
        }

        //=============================================================================
        // Send Encoded Frame
        //=============================================================================

        Result<void> BLETransport::sendEncodedFrame(
            const std::uint8_t *data,
            std::size_t length)
        {
            if (data == nullptr || length == 0)
            {
                return TransportError::InvalidParameter;
            }

            return m_driver.write(data, length);
        }

        //=============================================================================
        // Receive Frame
        //=============================================================================

        Result<void> BLETransport::receive(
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
                return result;
            }

            updateRxStatistics(length);

            notify(BLEEventType::FrameReceived);

            return {};
        }

        //=============================================================================
        // Receive Encoded Frame
        //=============================================================================

        Result<void> BLETransport::receiveEncodedFrame(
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
                notify(BLEEventType::RSSIUpdated);
            }

            return {};
        }

        //=============================================================================
        // Process
        //=============================================================================

        void BLETransport::process()
        {
            if (!m_initialized)
            {
                return;
            }

            m_driver.process();

            // Future:
            // - Connection state machine
            // - MTU negotiation
            // - Pairing manager
            // - Notification queue
            // - Retry scheduler
            // - Event dispatcher
        }

        //=============================================================================
        // State
        //=============================================================================

        bool BLETransport::isOpen() const noexcept
        {
            return m_open;
        }

        bool BLETransport::isInitialized() const noexcept
        {
            return m_initialized;
        }

        //=============================================================================
        // Statistics
        //=============================================================================

        const BLEStatistics &
        BLETransport::statistics() const noexcept
        {
            return m_statistics;
        }

        //=============================================================================
        // Update TX Statistics
        //=============================================================================

        void BLETransport::updateTxStatistics(
            std::size_t bytes) noexcept
        {
            ++m_statistics.txFrames;
            m_statistics.txBytes += bytes;
        }

        //=============================================================================
        // Update RX Statistics
        //=============================================================================

        void BLETransport::updateRxStatistics(
            std::size_t bytes) noexcept
        {
            ++m_statistics.rxFrames;
            m_statistics.rxBytes += bytes;
        }

        //=============================================================================
        // Notify Event
        //=============================================================================

        void BLETransport::notify(
            BLEEventType type)
        {
            BLEEvent event;

            event.type = type;

            // Future:
            // TransportBase::notifyObservers(event);
        }

    } // namespace Transport
} // namespace LoRaMesh