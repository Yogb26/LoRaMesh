/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : FixedVector.h
 *  Description : Fixed-capacity vector for embedded systems.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace LoRaMesh
{

template<typename T, std::size_t Capacity>
class FixedVector
{
public:

    using value_type = T;
    using size_type = std::size_t;
    using iterator = T*;
    using const_iterator = const T*;

    constexpr FixedVector() noexcept = default;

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
        return m_size >= Capacity;
    }

    constexpr void clear() noexcept
    {
        m_size = 0U;
    }

    [[nodiscard]]
    constexpr T& operator[](size_type index) noexcept
    {
        return m_data[index];
    }

    [[nodiscard]]
    constexpr const T& operator[](size_type index) const noexcept
    {
        return m_data[index];
    }

    [[nodiscard]]
    constexpr iterator begin() noexcept
    {
        return m_data.data();
    }

    [[nodiscard]]
    constexpr const_iterator begin() const noexcept
    {
        return m_data.data();
    }

    [[nodiscard]]
    constexpr iterator end() noexcept
    {
        return m_data.data() + m_size;
    }

    [[nodiscard]]
    constexpr const_iterator end() const noexcept
    {
        return m_data.data() + m_size;
    }

    [[nodiscard]]
    constexpr bool push_back(const T& value) noexcept
    {
        if (full())
        {
            return false;
        }

        m_data[m_size++] = value;
        return true;
    }

    [[nodiscard]]
    constexpr bool push_back(T&& value) noexcept
    {
        if (full())
        {
            return false;
        }

        m_data[m_size++] = std::move(value);
        return true;
    }

    [[nodiscard]]
    constexpr bool erase(size_type index) noexcept
    {
        if (index >= m_size)
        {
            return false;
        }

        for (size_type i = index; i + 1U < m_size; ++i)
        {
            m_data[i] = std::move(m_data[i + 1U]);
        }

        --m_size;
        return true;
    }

    [[nodiscard]]
    constexpr T& back() noexcept
    {
        return m_data[m_size - 1U];
    }

    [[nodiscard]]
    constexpr const T& back() const noexcept
    {
        return m_data[m_size - 1U];
    }

private:

    std::array<T, Capacity> m_data{};
    size_type m_size = 0U;
};

} // namespace LoRaMesh
