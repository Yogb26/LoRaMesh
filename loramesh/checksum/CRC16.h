/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : CRC16.h
 *  Description : CRC-16/CCITT-FALSE checksum implementation.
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
 * @brief CRC-16/CCITT-FALSE checksum.
 *
 * Parameters:
 *
 * Width      : 16
 * Polynomial : 0x1021
 * Init       : 0xFFFF
 * RefIn      : false
 * RefOut     : false
 * XorOut     : 0x0000
 */
struct CRC16
{
    using value_type = std::uint16_t;

    static constexpr ChecksumType Type =
        ChecksumType::CRC16;

    static constexpr value_type Polynomial =
        0x1021;

    static constexpr value_type InitialValue =
        0xFFFF;

    static constexpr value_type FinalXorValue =
        0x0000;

    static constexpr std::size_t Width = 16;

    static constexpr value_type TopBit =
        0x8000;

    //----------------------------------------------------------------------
    // Single Byte Update
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type update(
        value_type crc,
        std::uint8_t byte) noexcept
    {
        crc ^= static_cast<value_type>(
            static_cast<value_type>(byte) << 8);

        for (std::uint_fast8_t bit = 0; bit < 8; ++bit)
        {
            if (crc & TopBit)
            {
                crc = static_cast<value_type>(
                    (crc << 1) ^ Polynomial);
            }
            else
            {
                crc = static_cast<value_type>(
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
    // Incremental Calculation Context
    //----------------------------------------------------------------------

    class Context
    {
    public:

        using value_type = CRC16::value_type;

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
            m_crc = CRC16::update(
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

    }; // struct CRC16

//==============================================================================
// Convenience Aliases
//==============================================================================

using CRC16Calculator = ChecksumCalculator<CRC16>;

using CRC16Context = CRC16::Context;

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    IsChecksumAlgorithm_v<CRC16>,
    "CRC16 must satisfy the checksum algorithm interface.");

static_assert(
    std::is_trivially_copyable_v<CRC16>,
    "CRC16 must be trivially copyable.");

static_assert(
    std::is_trivially_copyable_v<CRC16::Context>,
    "CRC16::Context must be trivially copyable.");

static_assert(
    CRC16::Width == 16,
    "CRC16 width must be 16 bits.");

static_assert(
    sizeof(CRC16::value_type) == 2,
    "CRC16 value_type must be two bytes.");

static_assert(
    CRC16::Polynomial == 0x1021,
    "Unexpected CRC16 polynomial.");

static_assert(
    CRC16::InitialValue == 0xFFFF,
    "Unexpected CRC16 initial value.");

static_assert(
    CRC16::FinalXorValue == 0x0000,
    "Unexpected CRC16 final XOR value.");

//==============================================================================
// Compile-Time Self Test
//==============================================================================

namespace detail
{

constexpr std::array<std::uint8_t, 9> CRC16TestVector =
{
    '1','2','3','4','5','6','7','8','9'
};

static_assert(
    CRC16::compute(
        CRC16TestVector.data(),
        CRC16TestVector.size()) == 0x29B1,
    "CRC16 self-test failed.");

} // namespace detail

} // namespace LoRaMesh