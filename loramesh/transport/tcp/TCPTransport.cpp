/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : TCPTransport.cpp
 *  Description : TCP Transport Implementation.
 *
 ******************************************************************************/

#include "TCPTransport.h"

namespace LoRaMesh
{
    namespace Transport
    {

        //=============================================================================
        // Constructor
        //=============================================================================

        TCPTransport::TCPTransport(
            Drivers::TCPDriver &driver)
            : m_driver(driver)
        {
        }

        //=============================================================================
        // Initialize
        //=============================================================================

        Result<void> TCPTransport::initialize(
            const TCPConfig &config)
        {
            if (!TCPValidator::validate(config))
            {
                return Result<void>::failure();
            }

            m_config = config;

            m_statistics.reset();
            m_session.reset();
            m_linkMonitor.reset();
            m_retryScheduler.reset();

            m_initialized = true;

            notify(TCPEventType::Initialized);

            return Result<void>::success();
        }

        //=============================================================================
        // Open
        //=============================================================================

        Result<void> TCPTransport::open()
        {
            if (!m_initialized)
            {
                return Result<void>::failure();
            }

            notify(TCPEventType::Connecting);

            auto result = m_driver.connect(
                m_config.remoteEndPoint);

            if (!result)
            {
                ++m_statistics.connectionFailures;

                notify(TCPEventType::ConnectionTimeout);

                return result;
            }

            m_session.setConnectionState(
                TCPConnectionState::Connected);

            ++m_statistics.connectCount;

            m_open = true;

            notify(TCPEventType::Connected);

            return Result<void>::success();
        }

        //=============================================================================
        // Close
        //=============================================================================

        Result<void> TCPTransport::close()
        {
            auto result = m_driver.disconnect();

            m_session.setConnectionState(
                TCPConnectionState::Disconnected);

            ++m_statistics.disconnectCount;

            m_open = false;

            notify(TCPEventType::Closed);

            return result;
        }

        //=============================================================================
        // Process
        //=============================================================================

        void TCPTransport::process()
        {
            if (!m_open)
            {
                return;
            }

            m_session.updateActivity();

            m_retryScheduler.cleanup();
        }

        //=============================================================================
        // Send
        //=============================================================================

        Result<void> TCPTransport::send(
            const Frame::Frame &frame)
        {
            auto encoded =
                m_encoder.encode(frame);

            if (!encoded)
            {
                return Result<void>::failure();
            }

            auto result =
                sendEncodedFrame(
                    encoded->data(),
                    encoded->size());

            if (!result)
            {
                return result;
            }

            updateTxStatistics(encoded->size());

            notify(TCPEventType::FrameTransmitted);

            return Result<void>::success();
        }

        //=============================================================================
        // Receive
        //=============================================================================

        Result<void> TCPTransport::receive(
            Frame::Frame &frame)
        {
            std::uint8_t buffer[2048];

            std::size_t length = 0;

            auto result =
                receiveEncodedFrame(
                    buffer,
                    length);

            if (!result)
            {
                return result;
            }

            auto decoded =
                m_decoder.decode(
                    buffer,
                    length);

            if (!decoded)
            {
                return Result<void>::failure();
            }

            frame = *decoded;

            updateRxStatistics(length);

            notify(TCPEventType::FrameReceived);

            return Result<void>::success();
        }

        //=============================================================================
        // Send Encoded Frame
        //=============================================================================

        Result<void> TCPTransport::sendEncodedFrame(
            const std::uint8_t *data,
            std::size_t length)
        {
            return m_driver.send(
                data,
                length);
        }

        //=============================================================================
        // Receive Encoded Frame
        //=============================================================================

        Result<void> TCPTransport::receiveEncodedFrame(
            std::uint8_t *buffer,
            std::size_t &length)
        {
            return m_driver.receive(
                buffer,
                length);
        }

        //=============================================================================
        // Statistics
        //=============================================================================

        void TCPTransport::updateTxStatistics(
            std::size_t bytes) noexcept
        {
            ++m_statistics.txFrames;

            m_statistics.txBytes += bytes;
        }

        void TCPTransport::updateRxStatistics(
            std::size_t bytes) noexcept
        {
            ++m_statistics.rxFrames;

            m_statistics.rxBytes += bytes;
        }

        //=============================================================================
        // State
        //=============================================================================

        bool TCPTransport::isConnected() const noexcept
        {
            return m_session.isConnected();
        }

        bool TCPTransport::isOpen() const noexcept
        {
            return m_open;
        }

        bool TCPTransport::isInitialized() const noexcept
        {
            return m_initialized;
        }

        //=============================================================================
        // Accessors
        //=============================================================================

        const TCPConfig &
        TCPTransport::configuration() const noexcept
        {
            return m_config;
        }

        const TCPStatistics &
        TCPTransport::statistics() const noexcept
        {
            return m_statistics;
        }

        const TCPSessionManager &
        TCPTransport::session() const noexcept
        {
            return m_session;
        }

        const TCPLinkMonitor &
        TCPTransport::linkMonitor() const noexcept
        {
            return m_linkMonitor;
        }

        //=============================================================================
        // Events
        //=============================================================================

        void TCPTransport::notify(
            TCPEventType type)
        {
            TCPEvent event;

            event.type = type;

            event.connectionState =
                m_session.connectionState();

            // Event dispatch will be integrated
            // through TransportManager / Observer.
        }

    } // namespace Transport
} // namespace LoRaMesh