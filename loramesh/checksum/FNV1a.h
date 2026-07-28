/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : FNV1a.h
 *  Description : Fowler–Noll–Vo hash (FNV-1a).
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "ChecksumAlgorithm.h"

namespace LoRaMesh
{

//==============================================================================
// FNV Traits
//==============================================================================

template<typename T>
struct FNVTraits;

template<>
struct FNVTraits<std::uint32_t>
{
    using value_type = std::uint32_t;

    static constexpr ChecksumType Type =
        ChecksumType::FNV1A32;

    static constexpr value_type OffsetBasis =
        2166136261UL;

    static constexpr value_type Prime =
        16777619UL;
};

template<>
struct FNVTraits<std::uint64_t>
{
    using value_type = std::uint64_t;

    static constexpr ChecksumType Type =
        ChecksumType::Custom;

    static constexpr value_type OffsetBasis =
        14695981039346656037ULL;

    static constexpr value_type Prime =
        1099511628211ULL;
};

//==============================================================================
// FNV-1a
//==============================================================================

template<typename UInt>
struct FNV1a
{
    static_assert(
        std::is_unsigned_v<UInt>,
        "FNV1a requires an unsigned integer type.");

    using value_type = UInt;

    using Traits =
        FNVTraits<UInt>;

    static constexpr ChecksumType Type =
        Traits::Type;

    static constexpr value_type InitialValue =
        Traits::OffsetBasis;

    static constexpr value_type FinalXorValue =
        0;

    static constexpr value_type Prime =
        Traits::Prime;

    //----------------------------------------------------------------------
    // Single Byte Update
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type update(
        value_type hash,
        std::uint8_t byte) noexcept
    {
        hash ^= static_cast<value_type>(byte);
        hash *= Prime;

        return hash;
    }

    //----------------------------------------------------------------------
    // Raw Buffer
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type compute(
        const std::uint8_t* data,
        std::size_t length) noexcept
    {
        value_type hash = InitialValue;

        if ((data == nullptr) || (length == 0))
        {
            return hash;
        }

        for (std::size_t i = 0; i < length; ++i)
        {
            hash = update(
                hash,
                data[i]);
        }

        return hash;
    }

        //----------------------------------------------------------------------
    // Verification
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr bool verify(
        const std::uint8_t* data,
        std::size_t length,
        value_type expected) noexcept
    {
        return compute(data, length) == expected;
    }

    //----------------------------------------------------------------------
    // Incremental Calculation Context
    //----------------------------------------------------------------------

    class Context
    {
    public:

        using value_type = typename FNV1a::value_type;

        constexpr Context() noexcept
            : m_hash(InitialValue)
        {
        }

        constexpr explicit Context(
            value_type initial) noexcept
            : m_hash(initial)
        {
        }

        constexpr void reset() noexcept
        {
            m_hash = InitialValue;
        }

        constexpr void reset(
            value_type initial) noexcept
        {
            m_hash = initial;
        }

        //------------------------------------------------------------------
        // Update
        //------------------------------------------------------------------

        constexpr void update(
            std::uint8_t byte) noexcept
        {
            m_hash = FNV1a::update(
                m_hash,
                byte);
        }

        constexpr void update(
            const std::uint8_t* data,
            std::size_t length) noexcept
        {
            if ((data == nullptr) || (length == 0))
            {
                return;
            }

            for (std::size_t i = 0; i < length; ++i)
            {
                update(data[i]);
            }
        }

        template<std::size_t N>
        constexpr void update(
            const std::array<std::uint8_t, N>& data) noexcept
        {
            update(
                data.data(),
                N);
        }

        //------------------------------------------------------------------
        // Generic Byte Container
        //----------------------------------------------------------------------

        template<typename Container>
        constexpr auto update(
            const Container& container) noexcept
            -> decltype(
                container.data(),
                container.size(),
                void())
        {
            update(
                reinterpret_cast<const std::uint8_t*>(
                    container.data()),
                container.size());
        }

        //------------------------------------------------------------------
        // Result
        //----------------------------------------------------------------------

        [[nodiscard]]
        constexpr value_type value() const noexcept
        {
            return m_hash;
        }

        [[nodiscard]]
        constexpr operator value_type() const noexcept
        {
            return value();
        }

    private:

        value_type m_hash;

    };

    //----------------------------------------------------------------------
    // Compile-Time Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr std::size_t width() noexcept
    {
        return sizeof(value_type) * 8U;
    }

    [[nodiscard]]
    static constexpr value_type prime() noexcept
    {
        return Prime;
    }

    [[nodiscard]]
    static constexpr value_type offsetBasis() noexcept
    {
        return InitialValue;
    }

    [[nodiscard]]
    static constexpr value_type initialValue() noexcept
    {
        return InitialValue;
    }

    [[nodiscard]]
    static constexpr value_type finalXorValue() noexcept
    {
        return FinalXorValue;
    }

    }; // struct FNV1a

//==============================================================================
// Convenience Aliases
//==============================================================================

using FNV1a32 = FNV1a<std::uint32_t>;
using FNV1a64 = FNV1a<std::uint64_t>;

using FNV1a32Calculator = ChecksumCalculator<FNV1a32>;
using FNV1a64Calculator = ChecksumCalculator<FNV1a64>;

using FNV1a32Context = FNV1a32::Context;
using FNV1a64Context = FNV1a64::Context;

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    IsChecksumAlgorithm_v<FNV1a32>,
    "FNV1a32 must satisfy the checksum algorithm interface.");

static_assert(
    IsChecksumAlgorithm_v<FNV1a64>,
    "FNV1a64 must satisfy the checksum algorithm interface.");

static_assert(
    std::is_trivially_copyable_v<FNV1a32>,
    "FNV1a32 must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<FNV1a64>,
    "FNV1a64 must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<FNV1a32::Context>,
    "FNV1a32::Context must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<FNV1a64::Context>,
    "FNV1a64::Context must be trivially copyable.");

static_assert(
    sizeof(FNV1a32::value_type) == 4,
    "FNV1a32 value_type must be four bytes.");

static_assert(
    sizeof(FNV1a64::value_type) == 8,
    "FNV1a64 value_type must be eight bytes.");

static_assert(
    FNV1a32::Prime == 16777619UL,
    "Unexpected FNV1a32 prime.");

static_assert(
    FNV1a64::Prime == 1099511628211ULL,
    "Unexpected FNV1a64 prime.");

//==============================================================================
// Compile-Time Self Tests
//==============================================================================

namespace detail
{

constexpr std::array<std::uint8_t, 5> FNVTestVector =
{
    'h','e','l','l','o'
};

static_assert(
    FNV1a32::compute(
        FNVTestVector.data(),
        FNVTestVector.size()) == 0x4F9F2CABUL,
    "FNV1a32 self-test failed.");

static_assert(
    FNV1a64::compute(
        FNVTestVector.data(),
        FNVTestVector.size()) == 0xA430D84680AABD0BULL,
    "FNV1a64 self-test failed.");

} // namespace detail

} // namespace LoRaMesh