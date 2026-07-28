./******************************************************************************
  *
  *  LoRaMeshSDK
  *
  *  File        : TCPTransport.h
  *  Description : TCP Transport Implementation.
  *
  ******************************************************************************/

#pragma once

#include "../core/TransportBase.h"

#include "../../drivers/tcp/TCPDriver.h"

#include "../../frame/FrameDecoder.h"
#include "../../frame/FrameEncoder.h"

#include "TCPConfig.h"
#include "TCPEvents.h"
#include "TCPLinkMonitor.h"
#include "TCPRetryScheduler.h"
#include "TCPSessionManager.h"
#include "TCPStatistics.h"
#include "TCPValidator.h"

    namespace LoRaMesh
{
    namespace Transport
    {

        class TCPTransport final : public TransportBase
        {
        public:
            explicit TCPTransport(
                Drivers::TCPDriver &driver);

            ~TCPTransport() override = default;

            //-------------------------------------------------------------------------
            // Lifecycle
            //-------------------------------------------------------------------------

            Result<void> initialize(
                const TCPConfig &config);

            Result<void> open() override;

            Result<void> close() override;

            void process() override;

            //-------------------------------------------------------------------------
            // Frame Transport
            //-------------------------------------------------------------------------

            Result<void> send(
                const Frame::Frame &frame) override;

            Result<void> receive(
                Frame::Frame &frame) override;

            //-------------------------------------------------------------------------
            // Connection
            //-------------------------------------------------------------------------

            [[nodiscard]]
            bool isConnected() const noexcept;

            [[nodiscard]]
            bool isOpen() const noexcept override;

            [[nodiscard]]
            bool isInitialized() const noexcept;

            //-------------------------------------------------------------------------
            // Information
            //-------------------------------------------------------------------------

            [[nodiscard]]
            const TCPConfig &
            configuration() const noexcept;

            [[nodiscard]]
            const TCPStatistics &
            statistics() const noexcept;

            [[nodiscard]]
            const TCPSessionManager &
            session() const noexcept;

            [[nodiscard]]
            const TCPLinkMonitor &
            linkMonitor() const noexcept;

        private:
            //---------------------------------------------------------------------
            // Internal
            //---------------------------------------------------------------------

            Result<void> sendEncodedFrame(
                const std::uint8_t *data,
                std::size_t length);

            Result<void> receiveEncodedFrame(
                std::uint8_t *buffer,
                std::size_t &length);

            void updateTxStatistics(
                std::size_t bytes) noexcept;

            void updateRxStatistics(
                std::size_t bytes) noexcept;

            void notify(
                TCPEventType type);

        private:
            //---------------------------------------------------------------------
            // Driver
            //---------------------------------------------------------------------

            Drivers::TCPDriver &m_driver;

            //---------------------------------------------------------------------
            // Frame Processing
            //---------------------------------------------------------------------

            Frame::FrameEncoder m_encoder;

            Frame::FrameDecoder m_decoder;

            //---------------------------------------------------------------------
            // Configuration
            //---------------------------------------------------------------------

            TCPConfig m_config;

            //---------------------------------------------------------------------
            // Components
            //---------------------------------------------------------------------

            TCPSessionManager m_session;

            TCPLinkMonitor m_linkMonitor;

            TCPRetryScheduler<> m_retryScheduler;

            TCPStatistics m_statistics;

            //---------------------------------------------------------------------
            // State
            //---------------------------------------------------------------------

            bool m_initialized{false};

            bool m_open{false};
        };

    } // namespace Transport
} // namespace LoRaMesh