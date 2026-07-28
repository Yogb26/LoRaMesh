/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Frame.h
 * Description : Fixed-size frame container.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <algorithm>
#include <cstddef>
#include <cstdint>

#include <loramesh/base/Result.h>
#include <loramesh/base/Error.h>

namespace LoRaMesh
{

template<std::size_t Capacity>
class Frame
{
public:

    using value_type      = uint8_t;
    using size_type       = std::size_t;

    static constexpr size_type MaxCapacity = Capacity;

    constexpr Frame() noexcept = default;

    [[nodiscard]]
    constexpr size_type size() const noexcept
    {
        return m_size;
    }

    [[nodiscard]]
    constexpr size_type capacity() const noexcept
    {
        return Capacity;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_size == 0U;
    }

    [[nodiscard]]
    constexpr bool full() const noexcept
    {
        return m_size == Capacity;
    }

    [[nodiscard]]
    constexpr size_type remaining() const noexcept
    {
        return Capacity - m_size;
    }

    [[nodiscard]]
    uint8_t* data() noexcept
    {
        return m_buffer.data();
    }

    [[nodiscard]]
    const uint8_t* data() const noexcept
    {
        return m_buffer.data();
    }

    void clear() noexcept
    {
        m_size = 0U;
    }

    [[nodiscard]]
    Result<void> pushBack(uint8_t value) noexcept;

    [[nodiscard]]
    Result<void> append(
        const void* data,
        size_type length) noexcept;

private:

    std::array<uint8_t, Capacity> m_buffer{};

    size_type m_size{0};
};

} // namespace LoRaMesh