/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FrameTypes.h
 *  Description : Transport frame types used by encoder/decoder.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "FrameConfig.h"

namespace LoRaMesh
{
namespace Frame
{

#ifndef FRAME_ENABLE_CRC
#define FRAME_ENABLE_CRC 1
#endif

enum class FrameType : std::uint8_t
{
    Data = 0,
    Ack,
    Control,
    Fragment,
    Heartbeat
};

#pragma pack(push, 1)

struct FrameHeader
{
    std::uint16_t startOfFrame = 0;
    std::uint16_t length = 0;
    std::uint8_t version = 0;
    FrameType type = FrameType::Data;
    std::uint8_t flags = 0;
};

#pragma pack(pop)

static_assert(sizeof(FrameHeader) == HeaderSize,
              "FrameHeader must match wire header size");

class PayloadBuffer
{
public:

    [[nodiscard]]
    std::uint8_t* data() noexcept
    {
        return m_data.data();
    }

    [[nodiscard]]
    const std::uint8_t* data() const noexcept
    {
        return m_data.data();
    }

    [[nodiscard]]
    std::size_t size() const noexcept
    {
        return m_size;
    }

    [[nodiscard]]
    std::size_t capacity() const noexcept
    {
        return MaxPayloadSize;
    }

    void resize(std::size_t newSize) noexcept
    {
        if (newSize > MaxPayloadSize)
        {
            newSize = MaxPayloadSize;
        }

        m_size = newSize;
    }

    void clear() noexcept
    {
        m_size = 0U;
    }

private:

    std::array<std::uint8_t, MaxPayloadSize> m_data{};
    std::size_t m_size = 0U;
};

struct Frame
{
    static constexpr std::uint16_t SOF = 0xAA55U;

    FrameHeader header{};
    PayloadBuffer payload{};
    std::size_t payloadSize = 0U;
    std::uint16_t crc = 0U;

    void clear() noexcept
    {
        header = {};
        payload.clear();
        payloadSize = 0U;
        crc = 0U;
    }
};

} // namespace Frame
} // namespace LoRaMesh
