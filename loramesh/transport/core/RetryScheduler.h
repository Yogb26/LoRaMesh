/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : RetryScheduler.h
 *  Description : Generic retry scheduler.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"
#include "RetryEntry.h"
#include "RetryPolicy.h"

namespace LoRaMesh
{

    /**
     * @brief Generic retry scheduler.
     *
     * @tparam Capacity Maximum simultaneous retry entries.
     */
    template <std::size_t Capacity>
    class RetryScheduler
    {
    public:
        constexpr RetryScheduler() noexcept = default;

        //----------------------------------------------------------------------
        // Capacity
        //----------------------------------------------------------------------

        [[nodiscard]]
        constexpr std::size_t capacity() const noexcept
        {
            return Capacity;
        }

        [[nodiscard]]
        constexpr std::size_t size() const noexcept
        {
            return m_count;
        }

        [[nodiscard]]
        constexpr bool empty() const noexcept
        {
            return m_count == 0;
        }

        [[nodiscard]]
        constexpr bool full() const noexcept
        {
            return m_count >= Capacity;
        }

        //----------------------------------------------------------------------
        // Management
        //----------------------------------------------------------------------

        void reset() noexcept
        {
            for (auto &entry : m_entries)
            {
                entry.reset();
            }

            m_count = 0;
        }

        //----------------------------------------------------------------------
        // Schedule
        //----------------------------------------------------------------------

        [[nodiscard]]
        Result<void> schedule(
            std::uint32_t id,
            std::uint64_t timestamp,
            const RetryPolicy &policy) noexcept
        {
            if (full())
            {
                return ErrorCode::BufferFull;
            }

            if (find(id) != nullptr)
            {
                return ErrorCode::AlreadyExists;
            }

            RetryEntry entry;

            entry.id = id;
            entry.timestamp = timestamp;
            entry.timeout = policy.delay(0);
            entry.maximumRetries = policy.maximumRetries;
            entry.retryCount = 0;
            entry.active = true;

            m_entries[m_count++] = entry;

            return {};
        }

        //----------------------------------------------------------------------
        // Complete
        //----------------------------------------------------------------------

        [[nodiscard]]
        bool complete(std::uint32_t id) noexcept
        {
            for (std::size_t i = 0; i < m_count; ++i)
            {
                if (m_entries[i].id != id)
                    continue;

                remove(i);

                return true;
            }

            return false;
        }

        //----------------------------------------------------------------------
        // Retry
        //----------------------------------------------------------------------

        [[nodiscard]]
        RetryEntry *nextExpired(
            std::uint64_t now) noexcept
        {
            for (std::size_t i = 0; i < m_count; ++i)
            {
                auto &entry = m_entries[i];

                if (!entry.active)
                    continue;

                if ((now - entry.timestamp) >= entry.timeout)
                {
                    return &entry;
                }
            }

            return nullptr;
        }

        //----------------------------------------------------------------------
        // Update after retry
        //----------------------------------------------------------------------

        bool update(
            RetryEntry &entry,
            std::uint64_t now,
            const RetryPolicy &policy) noexcept
        {
            if (entry.exhausted())
            {
                complete(entry.id);
                return false;
            }

            entry.increment();

            entry.timestamp = now;

            entry.timeout =
                policy.delay(entry.retryCount);

            return true;
        }

        //----------------------------------------------------------------------
        // Lookup
        //----------------------------------------------------------------------

        [[nodiscard]]
        RetryEntry *find(
            std::uint32_t id) noexcept
        {
            for (std::size_t i = 0; i < m_count; ++i)
            {
                if (m_entries[i].id == id)
                {
                    return &m_entries[i];
                }
            }

            return nullptr;
        }

        [[nodiscard]]
        const RetryEntry *find(
            std::uint32_t id) const noexcept
        {
            for (std::size_t i = 0; i < m_count; ++i)
            {
                if (m_entries[i].id == id)
                {
                    return &m_entries[i];
                }
            }

            return nullptr;
        }

    private:
        void remove(std::size_t index) noexcept
        {
            for (std::size_t i = index;
                 i + 1 < m_count;
                 ++i)
            {
                m_entries[i] = m_entries[i + 1];
            }

            m_entries[--m_count].reset();
        }

    private:
        std::array<RetryEntry, Capacity> m_entries{};

        std::size_t m_count = 0;
    };

} // namespace LoRaMesh