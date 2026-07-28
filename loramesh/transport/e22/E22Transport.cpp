/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Transport.cpp
 *  Description : E22 Transport Implementation
 *
 ******************************************************************************/

#include "E22Transport.h"

#include "../../frame/FrameEncoder.h"
#include "../../frame/FrameDecoder.h"

namespace LoRaMesh
{
    namespace Transport
    {

        //=============================================================================
        // Constructor
        //=============================================================================

        E22Transport::E22Transport(
            Drivers::E22Driver &driver)
            : m_driver(driver)
        {
        }

        //=============================================================================
        // Initialize
        //=============================================================================

        Result<void> E22Transport::initialize(
            const E22Config &config)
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
            // Reset runtime statistics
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

            return {};
        }

        //=============================================================================
        // Open Transport
        //=============================================================================

        Result<void> E22Transport::open()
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

            return {};
        }

        //=============================================================================
        // Close Transport
        //=============================================================================

        Result<void> E22Transport::close()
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

            return {};
        }

        //=============================================================================
        // State
        //=============================================================================

        bool E22Transport::isOpen() const noexcept
        {
            return m_open;
        }

        bool E22Transport::isInitialized() const noexcept
        {
            return m_initialized;
        }

    } // namespace Transport
} // namespace LoRaMesh

//=============================================================================
// Send Frame
//=============================================================================

Result<void> E22Transport::send(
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

    //---------------------------------------------------------
    // Local TX Buffer
    //---------------------------------------------------------

    std::uint8_t buffer[512];

    std::size_t length = sizeof(buffer);

    //---------------------------------------------------------
    // Encode Frame
    //---------------------------------------------------------

    auto result = m_encoder.encode(
        frame,
        buffer,
        length);

    if (!result)
    {
        ++m_statistics.transportErrors;
        return result;
    }

    //---------------------------------------------------------
    // Send Encoded Data
    //---------------------------------------------------------

    result = sendEncodedFrame(
        buffer,
        length);

    if (!result)
    {
        ++m_statistics.transportErrors;
        return result;
    }

    //---------------------------------------------------------
    // Update Statistics
    //---------------------------------------------------------

    ++m_statistics.txFrames;

    m_statistics.txBytes += length;

    return {};
}

//=============================================================================
// Send Encoded Frame
//=============================================================================

Result<void> E22Transport::sendEncodedFrame(
    const std::uint8_t *data,
    std::size_t length)
{
    if (data == nullptr)
    {
        return TransportError::InvalidParameter;
    }

    if (length == 0)
    {
        return TransportError::InvalidParameter;
    }

    //---------------------------------------------------------
    // Retry Loop
    //---------------------------------------------------------

    std::uint8_t attempt = 0;

    while (attempt <= m_config.maxRetries)
    {
        auto result = m_driver.write(
            data,
            length);

        //-----------------------------------------------------
        // Success
        //-----------------------------------------------------

        if (result)
        {
            return {};
        }

        //-----------------------------------------------------
        // Retry
        //-----------------------------------------------------

        ++attempt;

        ++m_statistics.retries;
    }

    //---------------------------------------------------------
    // Failed
    //---------------------------------------------------------

    ++m_statistics.retryFailures;

    return TransportError::TransmitFailed;
}

//=============================================================================
// Receive Frame
//=============================================================================

Result<void> E22Transport::receive(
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

    //---------------------------------------------------------
    // RX Buffer
    //---------------------------------------------------------

    std::uint8_t buffer[512];

    std::size_t length = sizeof(buffer);

    //---------------------------------------------------------
    // Read Encoded Data
    //---------------------------------------------------------

    auto result = receiveEncodedFrame(
        buffer,
        length);

    if (!result)
    {
        return result;
    }

    //---------------------------------------------------------
    // Decode Frame
    //---------------------------------------------------------

    result = m_decoder.decode(
        buffer,
        length,
        frame);

    if (!result)
    {
        ++m_statistics.crcErrors;
        ++m_statistics.transportErrors;

        return result;
    }

    //---------------------------------------------------------
    // Update Statistics
    //---------------------------------------------------------

    ++m_statistics.rxFrames;

    m_statistics.rxBytes += length;

    return {};
}

//=============================================================================
// Receive Encoded Frame
//=============================================================================

Result<void> E22Transport::receiveEncodedFrame(
    std::uint8_t *buffer,
    std::size_t &length)
{
    if (buffer == nullptr)
    {
        return TransportError::InvalidParameter;
    }

    if (length == 0)
    {
        return TransportError::InvalidParameter;
    }

    //---------------------------------------------------------
    // Read From Driver
    //---------------------------------------------------------

    auto result = m_driver.read(
        buffer,
        length);

    if (!result)
    {
        return result;
    }

    //---------------------------------------------------------
    // Optional RSSI
    //---------------------------------------------------------

    if (m_config.enableRSSI)
    {
        std::int16_t rssi = 0;

        auto rssiResult = m_driver.getRSSI(rssi);

        if (rssiResult)
        {
            m_statistics.updateRSSI(rssi);
        }
    }

    return {};
}

//=============================================================================
// Process
//=============================================================================

void E22Transport::process()
{
    if (!m_initialized)
    {
        return;
    }

    //---------------------------------------------------------
    // Service Driver
    //---------------------------------------------------------

    m_driver.process();

    //---------------------------------------------------------
    // Future work
    //
    // - Handle pending TX queue
    // - Handle pending RX queue
    // - ACK timeout processing
    // - Retry scheduler
    // - Event dispatch
    //---------------------------------------------------------
}

//=============================================================================
// Statistics
//=============================================================================

const E22Statistics &
E22Transport::statistics() const noexcept
{
    return m_statistics;
}

//=============================================================================
// Update TX Statistics
//=============================================================================

void E22Transport::updateTxStatistics(
    std::size_t bytes) noexcept
{
    ++m_statistics.txFrames;

    m_statistics.txBytes += bytes;
}

//=============================================================================
// Update RX Statistics
//=============================================================================

void E22Transport::updateRxStatistics(
    std::size_t bytes) noexcept
{
    ++m_statistics.rxFrames;

    m_statistics.rxBytes += bytes;
}

//=============================================================================
// Notify Event
//=============================================================================

void E22Transport::notify(
    E22EventType type)
{
    E22Event event;

    event.type = type;

    // Future:
    // TransportBase::notifyObservers(event);
}