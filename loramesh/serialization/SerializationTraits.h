/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : SerializationTraits.h
 *  Description : Serialization customization point.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <type_traits>

#include "../utils/Error.h"
#include "../utils/Result.h"

namespace LoRaMesh
{

// Forward declarations
template<std::size_t Capacity>
class PacketWriter;

class PacketReader;

/**
 * @brief Primary serialization traits.
 *
 * Users specialize this template for custom types.
 *
 * Example:
 *
 * template<>
 * struct SerializationTraits<MyStruct>
 * {
 *     static Result<void> serialize(
 *         PacketWriter<255>& writer,
 *         const MyStruct& value);
 *
 *     static Result<MyStruct> deserialize(
 *         PacketReader& reader);
 * };
 */
template<typename T, typename Enable = void>
struct SerializationTraits;

//==============================================================================
// Trait Detection
//==============================================================================

namespace detail
{

template<typename T, typename = void>
struct HasSerializationTraits
    : std::false_type
{
};

template<typename T>
struct HasSerializationTraits<
    T,
    std::void_t<

        decltype(
            SerializationTraits<T>::serialize(
                std::declval<PacketWriter<255>&>(),
                std::declval<const T&>())),

        decltype(
            SerializationTraits<T>::deserialize(
                std::declval<PacketReader&>()))

    >>
    : std::true_type
{
};

} // namespace detail

//==============================================================================
// Helper Variable
//==============================================================================

template<typename T>
inline constexpr bool HasSerializationTraits_v =
    detail::HasSerializationTraits<T>::value;

//==============================================================================
// Primitive Types
//==============================================================================

template<>
struct SerializationTraits<
    uint8_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        uint8_t value);

    static Result<uint8_t> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<
    uint16_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        uint16_t value);

    static Result<uint16_t> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<
    uint32_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        uint32_t value);

    static Result<uint32_t> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<
    uint64_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        uint64_t value);

    static Result<uint64_t> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<
    int8_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        int8_t value);

    static Result<int8_t> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<
    int16_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        int16_t value);

    static Result<int16_t> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<
    int32_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        int32_t value);

    static Result<int32_t> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<
    int64_t>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        int64_t value);

    static Result<int64_t> deserialize(
        PacketReader& reader);
};

//==============================================================================
// Boolean
//==============================================================================

template<>
struct SerializationTraits<bool>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        bool value);

    static Result<bool> deserialize(
        PacketReader& reader);
};

//==============================================================================
// Character
//==============================================================================

template<>
struct SerializationTraits<char>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        char value);

    static Result<char> deserialize(
        PacketReader& reader);
};

//==============================================================================
// Floating Point
//==============================================================================

template<>
struct SerializationTraits<float>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        float value);

    static Result<float> deserialize(
        PacketReader& reader);
};

template<>
struct SerializationTraits<double>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        double value);

    static Result<double> deserialize(
        PacketReader& reader);
};

//==============================================================================
// Enum Support
//==============================================================================

template<typename T>
struct SerializationTraits<
    T,
    std::enable_if_t<std::is_enum_v<T>>>
{
    using Underlying = std::underlying_type_t<T>;

    static Result<void> serialize(
        PacketWriter<255>& writer,
        T value);

    static Result<T> deserialize(
        PacketReader& reader);
};

//==============================================================================
// std::array
//==============================================================================

template<typename T, std::size_t N>
struct SerializationTraits<std::array<T, N>>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        const std::array<T, N>& value);

    static Result<std::array<T, N>> deserialize(
        PacketReader& reader);
};

//==============================================================================
// C Array
//==============================================================================

template<typename T, std::size_t N>
struct SerializationTraits<T[N]>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        const T (&value)[N]);

    static Result<std::array<T, N>> deserialize(
        PacketReader& reader);
};

//==============================================================================
// Byte Array Convenience
//==============================================================================

template<std::size_t N>
struct SerializationTraits<std::array<uint8_t, N>>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        const std::array<uint8_t, N>& value);

    static Result<std::array<uint8_t, N>> deserialize(
        PacketReader& reader);
};

//==============================================================================
// Packet Support
//==============================================================================

template<std::size_t Capacity>
class Packet;

template<std::size_t Capacity>
struct SerializationTraits<Packet<Capacity>>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        const Packet<Capacity>& value);

    static Result<Packet<Capacity>> deserialize(
        PacketReader& reader);
};

//==============================================================================
// PacketView Support
//==============================================================================

class PacketView;

template<>
struct SerializationTraits<PacketView>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        const PacketView& value);

    static Result<PacketView> deserialize(
        PacketReader& reader);
};

//==============================================================================
// std::pair
//==============================================================================

template<typename T1, typename T2>
struct SerializationTraits<std::pair<T1, T2>>
{
    static Result<void> serialize(
        PacketWriter<255>& writer,
        const std::pair<T1, T2>& value);

    static Result<std::pair<T1, T2>> deserialize(
        PacketReader& reader);
};

//==============================================================================
// Serializable Detection
//==============================================================================

template<typename T>
inline constexpr bool IsSerializable_v =
    HasSerializationTraits_v<std::remove_cv_t<
        std::remove_reference_t<T>>>;

//==============================================================================
// Helper Functions
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr bool IsSerializable() noexcept
{
    return IsSerializable_v<T>;
}

template<typename T>
using SerializationResult =
    Result<T>;

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    HasSerializationTraits_v<uint8_t>,
    "uint8_t must be serializable.");

static_assert(
    HasSerializationTraits_v<uint16_t>,
    "uint16_t must be serializable.");

static_assert(
    HasSerializationTraits_v<uint32_t>,
    "uint32_t must be serializable.");

static_assert(
    HasSerializationTraits_v<float>,
    "float must be serializable.");

static_assert(
    HasSerializationTraits_v<double>,
    "double must be serializable.");

static_assert(
    HasSerializationTraits_v<bool>,
    "bool must be serializable.");

static_assert(
    HasSerializationTraits_v<char>,
    "char must be serializable.");

static_assert(
    HasSerializationTraits_v<std::array<uint8_t,16>>,
    "std::array must be serializable.");

//==============================================================================
// Template Implementation
//==============================================================================

#include "SerializationTraits.tpp"

} // namespace LoRaMesh