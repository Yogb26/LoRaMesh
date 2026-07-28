/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Span.h
 * Description : Non-owning contiguous view.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace LoRaMesh
{

template<typename T>
class Span
{
public:

    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using iterator = T*;
    using const_iterator = const T*;

    constexpr Span() noexcept = default;

    constexpr Span(pointer data, std::size_t size) noexcept
        : m_data(data),
          m_size(size)
    {
    }

    template<std::size_t N>
    constexpr Span(T (&array)[N]) noexcept
        : m_data(array),
          m_size(N)
    {
    }

    template<std::size_t N>
    constexpr Span(std::array<std::remove_const_t<T>, N>& array) noexcept
        : m_data(array.data()),
          m_size(N)
    {
    }

    [[nodiscard]]
    constexpr pointer data() const noexcept
    {
        return m_data;
    }

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_size;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_size == 0U;
    }

    [[nodiscard]]
    constexpr iterator begin() const noexcept
    {
        return m_data;
    }

    [[nodiscard]]
    constexpr iterator end() const noexcept
    {
        return m_data + m_size;
    }

    [[nodiscard]]
    constexpr reference operator[](std::size_t index) const noexcept
    {
        return m_data[index];
    }

private:

    pointer m_data = nullptr;
    std::size_t m_size = 0U;
};

} // namespace LoRaMesh
