/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : CRC32.h
 *  Description : CRC-32 (IEEE 802.3 / ZIP / Ethernet) checksum.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "ChecksumAlgorithm.h"

namespace LoRaMesh
{

/**
 * @brief CRC-32 IEEE (Ethernet/ZIP/PNG).
 *
 * Parameters:
 *
 * Width      : 32
 * Polynomial : 0x04C11DB7
 * Reflected  : 0xEDB88320
 * Init       : 0xFFFFFFFF
 * RefIn      : true
 * RefOut     : true
 * XorOut     : 0xFFFFFFFF
 */
struct CRC32
{
    using value_type = std::uint32_t;

    static constexpr ChecksumType Type =
        ChecksumType::CRC32;

    /// Reflected IEEE polynomial
    static constexpr value_type Polynomial =
        0xEDB88320UL;

    static constexpr value_type InitialValue =
        0xFFFFFFFFUL;

    static constexpr value_type FinalXorValue =
        0xFFFFFFFFUL;

    static constexpr std::size_t Width = 32;

    //----------------------------------------------------------------------
    // Single Byte Update
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type update(
        value_type crc,
        std::uint8_t byte) noexcept
    {
        crc ^= static_cast<value_type>(byte);

        for (std::uint_fast8_t bit = 0; bit < 8; ++bit)
        {
            if (crc & 1U)
            {
                crc =
                    (crc >> 1) ^ Polynomial;
            }
            else
            {
                crc >>= 1;
            }
        }

        return crc;
    }

    //----------------------------------------------------------------------
    // Raw Buffer
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type compute(
        const std::uint8_t* data,
        std::size_t length) noexcept
    {
        value_type crc = InitialValue;

        if ((data == nullptr) || (length == 0))
        {
            return crc ^ FinalXorValue;
        }

        for (std::size_t i = 0; i < length; ++i)
        {
            crc = update(
                crc,
                data[i]);
        }

        return crc ^ FinalXorValue;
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

        using value_type = CRC32::value_type;

        constexpr Context() noexcept
            : m_crc(InitialValue)
        {
        }

        constexpr explicit Context(
            value_type initial) noexcept
            : m_crc(initial)
        {
        }

        constexpr void reset() noexcept
        {
            m_crc = InitialValue;
        }

        constexpr void reset(
            value_type initial) noexcept
        {
            m_crc = initial;
        }

        //------------------------------------------------------------------
        // Update
        //------------------------------------------------------------------

        constexpr void update(
            std::uint8_t byte) noexcept
        {
            m_crc = CRC32::update(
                m_crc,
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
        // Result
        //------------------------------------------------------------------

        [[nodiscard]]
        constexpr value_type value() const noexcept
        {
            return m_crc ^ FinalXorValue;
        }

        [[nodiscard]]
        constexpr operator value_type() const noexcept
        {
            return value();
        }

    private:

        value_type m_crc;

    };

    //----------------------------------------------------------------------
    // Compile-Time Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr std::size_t width() noexcept
    {
        return Width;
    }

    [[nodiscard]]
    static constexpr value_type polynomial() noexcept
    {
        return Polynomial;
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

    }; // struct CRC32

//==============================================================================
// Convenience Aliases
//==============================================================================

using CRC32Calculator = ChecksumCalculator<CRC32>;

using CRC32Context = CRC32::Context;

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    IsChecksumAlgorithm_v<CRC32>,
    "CRC32 must satisfy the checksum algorithm interface.");

static_assert(
    std::is_trivially_copyable_v<CRC32>,
    "CRC32 must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<CRC32::Context>,
    "CRC32::Context must be trivially copyable.");

static_assert(
    CRC32::Width == 32,
    "CRC32 width must be 32 bits.");

static_assert(
    sizeof(CRC32::value_type) == 4,
    "CRC32 value_type must be four bytes.");

static_assert(
    CRC32::Polynomial == 0xEDB88320UL,
    "Unexpected CRC32 reflected polynomial.");

static_assert(
    CRC32::InitialValue == 0xFFFFFFFFUL,
    "Unexpected CRC32 initial value.");

static_assert(
    CRC32::FinalXorValue == 0xFFFFFFFFUL,
    "Unexpected CRC32 final XOR value.");

//==============================================================================
// Compile-Time Self Test
//==============================================================================

namespace detail
{

constexpr std::array<std::uint8_t, 9> CRC32TestVector =
{
    '1','2','3','4','5','6','7','8','9'
};

static_assert(
    CRC32::compute(
        CRC32TestVector.data(),
        CRC32TestVector.size()) == 0xCBF43926UL,
    "CRC32 self-test failed.");

} // namespace detail

} // namespace LoRaMesh