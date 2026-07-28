#pragma once

#include <loramesh/base/ByteSpan.h>
#include <loramesh/io/IByteChannel.h>

#include <deque>
#include <vector>

namespace LoRaMesh::Test
{

class MockByteChannel final : public IByteChannel
{
public:

    Result<Size> read(ByteSpan buffer) noexcept override
    {
        if (m_rx.empty())
        {
            return static_cast<Size>(0);
        }

        const Size toRead = std::min(buffer.size(), static_cast<Size>(m_rx.size()));
        for (Size i = 0; i < toRead; ++i)
        {
            buffer[i] = m_rx.front();
            m_rx.pop_front();
        }

        return toRead;
    }

    Result<Byte> peek() noexcept override
    {
        if (m_rx.empty())
        {
            return ErrorCode::BufferUnderflow;
        }

        return m_rx.front();
    }

    Size bytesAvailable() const noexcept override
    {
        return static_cast<Size>(m_rx.size());
    }

    bool isReadable() const noexcept override
    {
        return !m_rx.empty();
    }

    Result<Size> write(ConstByteSpan data) noexcept override
    {
        m_tx.insert(m_tx.end(), data.begin(), data.end());
        return data.size();
    }

    Result<void> writeByte(Byte value) noexcept override
    {
        m_tx.push_back(value);
        return {};
    }

    Result<void> flush() noexcept override
    {
        return {};
    }

    bool isWritable() const noexcept override
    {
        return m_open;
    }

    Result<void> open() noexcept override
    {
        m_open = true;
        m_channelState = ChannelState::Open;
        return {};
    }

    Result<void> close() noexcept override
    {
        m_open = false;
        m_channelState = ChannelState::Closed;
        return {};
    }

    bool isOpen() const noexcept override
    {
        return m_open;
    }

    ChannelState state() const noexcept override
    {
        return m_channelState;
    }

    ChannelCapabilities capabilities() const noexcept override
    {
        ChannelCapabilities caps;
        caps.set(ChannelCapability::Read);
        caps.set(ChannelCapability::Write);
        return caps;
    }

    void pushRx(const std::uint8_t* data, std::size_t length)
    {
        m_rx.insert(m_rx.end(), data, data + length);
    }

    [[nodiscard]]
    std::size_t txSize() const noexcept
    {
        return m_tx.size();
    }

private:

    bool m_open = false;
    ChannelState m_channelState = ChannelState::Closed;
    std::deque<std::uint8_t> m_rx;
    std::vector<std::uint8_t> m_tx;
};

} // namespace LoRaMesh::Test
