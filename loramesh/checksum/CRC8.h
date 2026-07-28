/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : CRC8.h
 *  Description : CRC-8 checksum implementation.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "ChecksumAlgorithm.h"

namespace LoRaMesh
{

/**
 * @brief CRC-8 (ATM / HEC) checksum.
 *
 * Parameters:
 *
 * Width      : 8
 * Polynomial : 0x07
 * Init       : 0x00
 * RefIn      : false
 * RefOut     : false
 * XorOut     : 0x00
 */
struct CRC8
{
    using value_type = std::uint8_t;

    static constexpr ChecksumType Type =
        ChecksumType::CRC8;

    static constexpr value_type Polynomial =
        0x07;

    static constexpr value_type InitialValue =
        0x00;

    static constexpr value_type FinalXorValue =
        0x00;

    static constexpr std::size_t Width = 8;

    static constexpr std::size_t TopBit = 0x80;

    //----------------------------------------------------------------------
    // Single Byte Update
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type update(
        value_type crc,
        std::uint8_t byte) noexcept
    {
        crc ^= byte;

        for (std::uint_fast8_t bit = 0; bit < 8; ++bit)
        {
            if (crc & TopBit)
            {
                crc =
                    static_cast<value_type>(
                        (crc << 1) ^ Polynomial);
            }
            else
            {
                crc =
                    static_cast<value_type>(
                        crc << 1);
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

        if (data == nullptr)
        {
            return static_cast<value_type>(
                crc ^ FinalXorValue);
        }

        for (std::size_t i = 0; i < length; ++i)
        {
            crc = update(
                crc,
                data[i]);
        }

        return static_cast<value_type>(
            crc ^ FinalXorValue);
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
    // Incremental Calculation
    //----------------------------------------------------------------------

    class Context
    {
    public:

        using value_type = CRC8::value_type;

        constexpr Context() noexcept
            : m_crc(InitialValue)
        {
        }

        constexpr void reset() noexcept
        {
            m_crc = InitialValue;
        }

        constexpr void update(
            std::uint8_t byte) noexcept
        {
            m_crc = CRC8::update(
                m_crc,
                byte);
        }

        constexpr void update(
            const std::uint8_t* data,
            std::size_t length) noexcept
        {
            if (data == nullptr)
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

        [[nodiscard]]
        constexpr value_type value() const noexcept
        {
            return static_cast<value_type>(
                m_crc ^ FinalXorValue);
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

    }; // struct CRC8

//==============================================================================
// Convenience Aliases
//==============================================================================

using CRC8Calculator = ChecksumCalculator<CRC8>;

using CRC8Context = CRC8::Context;

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    IsChecksumAlgorithm_v<CRC8>,
    "CRC8 must satisfy the checksum algorithm interface.");

static_assert(
    std::is_trivially_copyable_v<CRC8>,
    "CRC8 must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<CRC8::Context>,
    "CRC8::Context must be trivially copyable.");

static_assert(
    CRC8::Width == 8,
    "CRC8 width must be 8 bits.");

static_assert(
    sizeof(CRC8::value_type) == 1,
    "CRC8 value_type must be one byte.");

static_assert(
    CRC8::Polynomial == 0x07,
    "Unexpected CRC8 polynomial.");

static_assert(
    CRC8::InitialValue == 0x00,
    "Unexpected CRC8 initial value.");

static_assert(
    CRC8::FinalXorValue == 0x00,
    "Unexpected CRC8 final XOR value.");

//==============================================================================
// Optional Compile-Time Self Test
//==============================================================================

namespace detail
{

constexpr std::array<std::uint8_t, 9> CRC8TestVector =
{
    '1','2','3','4','5','6','7','8','9'
};

static_assert(
    CRC8::compute(
        CRC8TestVector.data(),
        CRC8TestVector.size()) == 0xF4,
    "CRC8 self-test failed.");

} // namespace detail

} // namespace LoRaMesh