/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : ChecksumFactory.h
 *  Description : Compile-time checksum factory and runtime dispatcher.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "ChecksumAlgorithm.h"
#include "CRC8.h"
#include "CRC16.h"
#include "CRC32.h"
#include "FNV1a.h"

namespace LoRaMesh
{

//==============================================================================
// ChecksumType -> Algorithm Mapping
//==============================================================================

template<ChecksumType Type>
struct ChecksumFactory;

//------------------------------------------------------------------------------

template<>
struct ChecksumFactory<ChecksumType::CRC8>
{
    using algorithm_type = CRC8;
};

//------------------------------------------------------------------------------

template<>
struct ChecksumFactory<ChecksumType::CRC16>
{
    using algorithm_type = CRC16;
};

//------------------------------------------------------------------------------

template<>
struct ChecksumFactory<ChecksumType::CRC32>
{
    using algorithm_type = CRC32;
};

//------------------------------------------------------------------------------

template<>
struct ChecksumFactory<ChecksumType::FNV1A32>
{
    using algorithm_type = FNV1a32;
};

#ifdef LORAMESH_ENABLE_FNV64

template<>
struct ChecksumFactory<ChecksumType::FNV1A64>
{
    using algorithm_type = FNV1a64;
};

#endif

//==============================================================================
// Helper Alias
//==============================================================================

template<ChecksumType Type>
using ChecksumAlgorithm_t =
    typename ChecksumFactory<Type>::algorithm_type;

//==============================================================================
// Compile-Time Compute
//==============================================================================

template<ChecksumType Type>
[[nodiscard]]
constexpr auto ComputeChecksum(
    const std::uint8_t* data,
    std::size_t length) noexcept
{
    using Algorithm =
        ChecksumAlgorithm_t<Type>;

    return Algorithm::compute(
        data,
        length);
}

//==============================================================================
// Runtime Dispatcher
//==============================================================================

class RuntimeChecksum
{
public:

    using value_type = std::uint64_t;

    //----------------------------------------------------------------------
    // Compute
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr Result<value_type> compute(
        ChecksumType type,
        const std::uint8_t* data,
        std::size_t length) noexcept
    {
        switch (type)
        {
            case ChecksumType::None:
                return value_type{0};

            case ChecksumType::CRC8:
                return static_cast<value_type>(
                    CRC8::compute(
                        data,
                        length));

            case ChecksumType::CRC16:
                return static_cast<value_type>(
                    CRC16::compute(
                        data,
                        length));

            case ChecksumType::CRC32:
                return static_cast<value_type>(
                    CRC32::compute(
                        data,
                        length));

            case ChecksumType::FNV1A32:
                return static_cast<value_type>(
                    FNV1a32::compute(
                        data,
                        length));

#ifdef LORAMESH_ENABLE_FNV64

            case ChecksumType::FNV1A64:
                return static_cast<value_type>(
                    FNV1a64::compute(
                        data,
                        length));

#endif

            default:
                return Error::invalidArgument(ErrorDomain::Checksum);
        }
    }

    //----------------------------------------------------------------------
    // Verify
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr Result<bool> verify(
        ChecksumType type,
        const std::uint8_t* data,
        std::size_t length,
        value_type expected) noexcept
    {
        auto checksum =
            compute(
                type,
                data,
                length);

        if (!checksum)
        {
            return checksum.error();
        }

        return checksum.value() == expected;
    }

    //----------------------------------------------------------------------
    // Information
    //----------------------------------------------------------------------

    [[nodiscard]]
    static constexpr bool supported(
        ChecksumType type) noexcept
    {
        switch (type)
        {
            case ChecksumType::None:
            case ChecksumType::CRC8:
            case ChecksumType::CRC16:
            case ChecksumType::CRC32:
            case ChecksumType::FNV1A32:

#ifdef LORAMESH_ENABLE_FNV64
            case ChecksumType::FNV1A64:
#endif

                return true;

            default:
                return false;
        }
    }

    [[nodiscard]]
    static constexpr std::size_t width(
        ChecksumType type) noexcept
    {
        switch (type)
        {
            case ChecksumType::CRC8:
                return 8;

            case ChecksumType::CRC16:
                return 16;

            case ChecksumType::CRC32:
                return 32;

            case ChecksumType::FNV1A32:
                return 32;

#ifdef LORAMESH_ENABLE_FNV64
            case ChecksumType::FNV1A64:
                return 64;
#endif

            default:
                return 0;
        }
    }
};

//==============================================================================
// Packet Overloads
//==============================================================================

template<std::size_t Capacity>
[[nodiscard]]
inline Result<RuntimeChecksum::value_type> ComputeChecksum(
    ChecksumType type,
    const Packet<Capacity>& packet) noexcept
{
    return RuntimeChecksum::compute(
        type,
        packet.data(),
        packet.size());
}

[[nodiscard]]
inline Result<RuntimeChecksum::value_type> ComputeChecksum(
    ChecksumType type,
    const PacketView& packet) noexcept
{
    return RuntimeChecksum::compute(
        type,
        packet.data(),
        packet.size());
}

//==============================================================================
// Checksum Information
//==============================================================================

[[nodiscard]]
constexpr const char* ChecksumName(
    ChecksumType type) noexcept
{
    switch (type)
    {
        case ChecksumType::None:
            return "None";

        case ChecksumType::CRC8:
            return "CRC8";

        case ChecksumType::CRC16:
            return "CRC16";

        case ChecksumType::CRC32:
            return "CRC32";

        case ChecksumType::FNV1A32:
            return "FNV1A32";

#ifdef LORAMESH_ENABLE_FNV64

        case ChecksumType::FNV1A64:
            return "FNV1A64";

#endif

        default:
            return "Unknown";
    }
}

[[nodiscard]]
constexpr ChecksumType ChecksumTypeFromWidth(
    std::size_t bits) noexcept
{
    switch (bits)
    {
        case 8:
            return ChecksumType::CRC8;

        case 16:
            return ChecksumType::CRC16;

        case 32:
            return ChecksumType::CRC32;

#ifdef LORAMESH_ENABLE_FNV64

        case 64:
            return ChecksumType::FNV1A64;

#endif

        default:
            return ChecksumType::None;
    }
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    std::is_trivially_copyable_v<RuntimeChecksum>,
    "RuntimeChecksum must be trivially copyable.");

static_assert(
    sizeof(RuntimeChecksum::value_type) == 8,
    "Runtime checksum value must be 64 bits.");

static_assert(
    std::is_same_v<
        ChecksumAlgorithm_t<ChecksumType::CRC8>,
        CRC8>);

static_assert(
    std::is_same_v<
        ChecksumAlgorithm_t<ChecksumType::CRC16>,
        CRC16>);

static_assert(
    std::is_same_v<
        ChecksumAlgorithm_t<ChecksumType::CRC32>,
        CRC32>);

static_assert(
    std::is_same_v<
        ChecksumAlgorithm_t<ChecksumType::FNV1A32>,
        FNV1a32>);

} // namespace LoRaMesh