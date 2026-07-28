#pragma once

#include <loramesh/base/Error.h>
#include <loramesh/drivers/core/IDriver.h>

#include <algorithm>
#include <vector>

namespace LoRaMesh::Test
{

class MockDriver final : public IDriver
{
public:

    DriverType type() const noexcept override
    {
        return DriverType::Custom;
    }

    DriverState state() const noexcept override
    {
        return m_state;
    }

    DriverMode mode() const noexcept override
    {
        return DriverMode::Duplex;
    }

    DriverCapabilities capabilities() const noexcept override
    {
        return static_cast<DriverCapabilities>(
            DriverCapability::Receive |
            DriverCapability::Transmit);
    }

    Result<void> initialize() noexcept override
    {
        m_state = DriverState::Initialized;
        return {};
    }

    Result<void> start() noexcept override
    {
        m_state = DriverState::Started;
        return {};
    }

    Result<void> stop() noexcept override
    {
        m_state = DriverState::Stopped;
        return {};
    }

    void reset() noexcept override
    {
        m_rxBuffer.clear();
        m_txBuffer.clear();
        m_state = DriverState::Uninitialized;
    }

    void poll() noexcept override
    {
    }

    bool ready() const noexcept override
    {
        return m_state == DriverState::Initialized ||
               m_state == DriverState::Started;
    }

    bool connected() const noexcept override
    {
        return ready();
    }

    Result<std::size_t> write(
        const void* data,
        std::size_t length) noexcept override
    {
        if (data == nullptr)
        {
            return Error::invalidArgument(ErrorDomain::Driver);
        }

        const auto* bytes = static_cast<const std::uint8_t*>(data);
        m_txBuffer.insert(m_txBuffer.end(), bytes, bytes + length);
        return length;
    }

    Result<std::size_t> read(
        void* buffer,
        std::size_t length) noexcept override
    {
        if (buffer == nullptr)
        {
            return Error::invalidArgument(ErrorDomain::Driver);
        }

        const std::size_t toRead = std::min(length, m_rxBuffer.size());
        auto* out = static_cast<std::uint8_t*>(buffer);

        for (std::size_t i = 0; i < toRead; ++i)
        {
            out[i] = m_rxBuffer[i];
        }

        m_rxBuffer.erase(
            m_rxBuffer.begin(),
            m_rxBuffer.begin() + static_cast<std::ptrdiff_t>(toRead));

        return toRead;
    }

    std::size_t available() const noexcept override
    {
        return m_rxBuffer.size();
    }

    void flush() noexcept override
    {
        m_rxBuffer.clear();
    }

    void pushRx(const std::uint8_t* data, std::size_t length)
    {
        m_rxBuffer.insert(m_rxBuffer.end(), data, data + length);
    }

    [[nodiscard]]
    std::size_t txSize() const noexcept
    {
        return m_txBuffer.size();
    }

private:

    DriverState m_state = DriverState::Uninitialized;
    std::vector<std::uint8_t> m_rxBuffer;
    std::vector<std::uint8_t> m_txBuffer;
};

} // namespace LoRaMesh::Test
