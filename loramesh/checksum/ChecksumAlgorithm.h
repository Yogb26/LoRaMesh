/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : ChecksumAlgorithm.h
 *  Description : Compile-time checksum algorithm interface and utilities.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "loramesh/packet/Packet.h"
#include "loramesh/packet/PacketView.h"

namespace LoRaMesh
{

//==============================================================================
// Checksum Types
//==============================================================================

enum class ChecksumType : std::uint8_t
{
    None    = 0,
    XOR8    = 1,
    CRC8    = 2,
    CRC16   = 3,
    CRC32   = 4,
    FNV1A32 = 5,
    Custom  = 255
};

//==============================================================================
// Checksum Traits
//==============================================================================

template<typename Algorithm>
struct ChecksumTraits
{
    using value_type = typename Algorithm::value_type;

    static constexpr std::size_t Width =
        sizeof(value_type);

    static constexpr ChecksumType Type =
        Algorithm::Type;

    static constexpr value_type InitialValue =
        Algorithm::InitialValue;

    static constexpr value_type FinalXorValue =
        Algorithm::FinalXorValue;
};

//==============================================================================
// Checksum Detection
//==============================================================================

template<typename T, typename = void>
struct IsChecksumAlgorithm :
    std::false_type
{
};

template<typename T>
struct IsChecksumAlgorithm<
    T,
    std::void_t<
        typename T::value_type,
        decltype(T::Type),
        decltype(T::InitialValue),
        decltype(T::FinalXorValue),
        decltype(T::compute(
            static_cast<const std::uint8_t*>(nullptr),
            std::size_t{}))
    >
> : std::true_type
{
};

template<typename T>
inline constexpr bool
IsChecksumAlgorithm_v =
    IsChecksumAlgorithm<T>::value;

//==============================================================================
// Checksum Calculator
//==============================================================================

template<typename Algorithm>
class ChecksumCalculator
{
public:

    static_assert(
        IsChecksumAlgorithm_v<Algorithm>,
        "Algorithm does not satisfy checksum interface.");

    using value_type =
        typename Algorithm::value_type;

    using algorithm_type =
        Algorithm;

    static constexpr ChecksumType Type =
        Algorithm::Type;

    constexpr ChecksumCalculator() noexcept = default;

    ~ChecksumCalculator() = default;

        //----------------------------------------------------------------------
    // Raw Buffer
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type compute(
        const std::uint8_t* data,
        std::size_t length) noexcept
    {
        return Algorithm::compute(data, length);
    }

    [[nodiscard]]
    static constexpr bool verify(
        const std::uint8_t* data,
        std::size_t length,
        value_type expected) noexcept
    {
        return compute(data, length) == expected;
    }

    //----------------------------------------------------------------------
    // std::array
    //----------------------------------------------------------------------

    template<std::size_t N>
    [[nodiscard]]
    static constexpr value_type compute(
        const std::array<std::uint8_t, N>& data) noexcept
    {
        return compute(data.data(), N);
    }

    template<std::size_t N>
    [[nodiscard]]
    static constexpr bool verify(
        const std::array<std::uint8_t, N>& data,
        value_type expected) noexcept
    {
        return verify(data.data(), N, expected);
    }

    //----------------------------------------------------------------------
    // Packet
    //----------------------------------------------------------------------

    template<std::size_t Capacity>
    [[nodiscard]]
    static value_type compute(
        const Packet<Capacity>& packet) noexcept
    {
        return compute(
            packet.data(),
            packet.size());
    }

    template<std::size_t Capacity>
    [[nodiscard]]
    static bool verify(
        const Packet<Capacity>& packet,
        value_type expected) noexcept
    {
        return verify(
            packet.data(),
            packet.size(),
            expected);
    }

    //----------------------------------------------------------------------
    // PacketView
    //----------------------------------------------------------------------

    [[nodiscard]]
    static value_type compute(
        const PacketView& packet) noexcept
    {
        return compute(
            packet.data(),
            packet.size());
    }

    [[nodiscard]]
    static bool verify(
        const PacketView& packet,
        value_type expected) noexcept
    {
        return verify(
            packet.data(),
            packet.size(),
            expected);
    }

    //----------------------------------------------------------------------
    // Generic Byte Container
    //----------------------------------------------------------------------

    template<typename Container>
    [[nodiscard]]
    static auto compute(
        const Container& container) noexcept
        -> decltype(
            container.data(),
            container.size(),
            value_type{})
    {
        return compute(
            reinterpret_cast<const std::uint8_t*>(
                container.data()),
            container.size());
    }

    template<typename Container>
    [[nodiscard]]
    static auto verify(
        const Container& container,
        value_type expected) noexcept
        -> decltype(
            container.data(),
            container.size(),
            bool{})
    {
        return verify(
            reinterpret_cast<const std::uint8_t*>(
                container.data()),
            container.size(),
            expected);
    }

    //----------------------------------------------------------------------
    // Empty Buffer
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr value_type empty() noexcept
    {
        return compute(nullptr, 0);
    }

    //----------------------------------------------------------------------
    // Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr std::size_t width() noexcept
    {
        return sizeof(value_type);
    }

    [[nodiscard]]
    static constexpr ChecksumType type() noexcept
    {
        return Type;
    }

    private:

    ChecksumCalculator() = delete;

}; // class ChecksumCalculator

//==============================================================================
// Convenience Aliases
//==============================================================================

template<typename Algorithm>
using Checksum = ChecksumCalculator<Algorithm>;

//==============================================================================
// Utility Functions
//==============================================================================

template<typename Algorithm>
[[nodiscard]]
constexpr auto ComputeChecksum(
    const std::uint8_t* data,
    std::size_t length) noexcept
    -> typename Algorithm::value_type
{
    return ChecksumCalculator<Algorithm>::compute(
        data,
        length);
}

template<typename Algorithm, std::size_t Capacity>
[[nodiscard]]
auto ComputeChecksum(
    const Packet<Capacity>& packet) noexcept
    -> typename Algorithm::value_type
{
    return ChecksumCalculator<Algorithm>::compute(
        packet);
}

template<typename Algorithm>
[[nodiscard]]
auto ComputeChecksum(
    const PacketView& packet) noexcept
    -> typename Algorithm::value_type
{
    return ChecksumCalculator<Algorithm>::compute(
        packet);
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    std::is_enum_v<ChecksumType>,
    "ChecksumType must be an enum.");

static_assert(
    std::is_trivially_copyable_v<ChecksumType>,
    "ChecksumType must be trivially copyable.");

static_assert(
    sizeof(ChecksumType) == sizeof(std::uint8_t),
    "ChecksumType must occupy one byte.");

static_assert(
    IsChecksumAlgorithm_v<ChecksumCalculator<
        struct DummyAlgorithm>> == false,
    "ChecksumCalculator must not satisfy the checksum algorithm interface.");

} // namespace LoRaMesh