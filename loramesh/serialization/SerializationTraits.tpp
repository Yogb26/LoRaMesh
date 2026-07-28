/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : SerializationTraits.tpp
 *  Description : Template implementations.
 *
 ******************************************************************************/

#pragma once

#include <cstring>
#include <type_traits>

namespace LoRaMesh
{

//==============================================================================
// Enum Serialization
//==============================================================================

template<typename T>
template<std::size_t Capacity>
Result<void>
SerializationTraits<
    T,
    std::enable_if_t<std::is_enum_v<T>>
>::serialize(
    PacketWriter<Capacity>& writer,
    T value)
{
    using Underlying =
        std::underlying_type_t<T>;

    return writer.template write<Underlying>(
        static_cast<Underlying>(value));
}

template<typename T>
Result<T>
SerializationTraits<
    T,
    std::enable_if_t<std::is_enum_v<T>>
>::deserialize(
    PacketReader& reader)
{
    using Underlying =
        std::underlying_type_t<T>;

    auto result =
        reader.template read<Underlying>();

    if (!result)
    {
        return Result<T>(result.error());
    }

    return static_cast<T>(result.value());
}

//==============================================================================
// std::array
//==============================================================================

template<typename T, std::size_t N>
template<std::size_t Capacity>
Result<void>
SerializationTraits<
    std::array<T, N>
>::serialize(
    PacketWriter<Capacity>& writer,
    const std::array<T, N>& value)
{
    for (const auto& item : value)
    {
        auto result =
            writer.writeObject(item);

        if (!result)
        {
            return result;
        }
    }

    return {};
}

template<typename T, std::size_t N>
Result<std::array<T, N>>
SerializationTraits<
    std::array<T, N>
>::deserialize(
    PacketReader& reader)
{
    std::array<T, N> value;

    for (auto& item : value)
    {
        auto result =
            reader.template readObject<T>();

        if (!result)
        {
            return Result<
                std::array<T, N>
            >(result.error());
        }

        item = result.value();
    }

    return value;
}

//==============================================================================
// Byte Array Specialization
//==============================================================================

template<std::size_t N>
template<std::size_t Capacity>
Result<void>
SerializationTraits<
    std::array<uint8_t, N>
>::serialize(
    PacketWriter<Capacity>& writer,
    const std::array<uint8_t, N>& value)
{
    return writer.writeBytes(
        value.data(),
        value.size());
}

template<std::size_t N>
Result<std::array<uint8_t, N>>
SerializationTraits<
    std::array<uint8_t, N>
>::deserialize(
    PacketReader& reader)
{
    std::array<uint8_t, N> value;

    auto result =
        reader.readBytes(
            value.data(),
            value.size());

    if (!result)
    {
        return Result<
            std::array<uint8_t, N>
        >(result.error());
    }

    return value;
}

//==============================================================================
// Boolean
//==============================================================================

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<bool>::serialize(
    PacketWriter<Capacity>& writer,
    bool value)
{
    return writer.writeBool(value);
}

inline Result<bool>
SerializationTraits<bool>::deserialize(
    PacketReader& reader)
{
    return reader.readBool();
}

//==============================================================================
// Character
//==============================================================================

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<char>::serialize(
    PacketWriter<Capacity>& writer,
    char value)
{
    return writer.writeChar(value);
}

inline Result<char>
SerializationTraits<char>::deserialize(
    PacketReader& reader)
{
    return reader.readChar();
}

//==============================================================================
// Floating Point
//==============================================================================

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<float>::serialize(
    PacketWriter<Capacity>& writer,
    float value)
{
    return writer.writeFloat(value);
}

inline Result<float>
SerializationTraits<float>::deserialize(
    PacketReader& reader)
{
    return reader.readFloat();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<double>::serialize(
    PacketWriter<Capacity>& writer,
    double value)
{
    return writer.writeDouble(value);
}

inline Result<double>
SerializationTraits<double>::deserialize(
    PacketReader& reader)
{
    return reader.readDouble();
}

//==============================================================================
// Integer Types
//==============================================================================

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<uint8_t>::serialize(
    PacketWriter<Capacity>& writer,
    uint8_t value)
{
    return writer.write<uint8_t>(value);
}

inline Result<uint8_t>
SerializationTraits<uint8_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<uint8_t>();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<uint16_t>::serialize(
    PacketWriter<Capacity>& writer,
    uint16_t value)
{
    return writer.write<uint16_t>(value);
}

inline Result<uint16_t>
SerializationTraits<uint16_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<uint16_t>();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<uint32_t>::serialize(
    PacketWriter<Capacity>& writer,
    uint32_t value)
{
    return writer.write<uint32_t>(value);
}

inline Result<uint32_t>
SerializationTraits<uint32_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<uint32_t>();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<uint64_t>::serialize(
    PacketWriter<Capacity>& writer,
    uint64_t value)
{
    return writer.write<uint64_t>(value);
}

inline Result<uint64_t>
SerializationTraits<uint64_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<uint64_t>();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<int8_t>::serialize(
    PacketWriter<Capacity>& writer,
    int8_t value)
{
    return writer.write<int8_t>(value);
}

inline Result<int8_t>
SerializationTraits<int8_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<int8_t>();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<int16_t>::serialize(
    PacketWriter<Capacity>& writer,
    int16_t value)
{
    return writer.write<int16_t>(value);
}

inline Result<int16_t>
SerializationTraits<int16_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<int16_t>();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<int32_t>::serialize(
    PacketWriter<Capacity>& writer,
    int32_t value)
{
    return writer.write<int32_t>(value);
}

inline Result<int32_t>
SerializationTraits<int32_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<int32_t>();
}

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<int64_t>::serialize(
    PacketWriter<Capacity>& writer,
    int64_t value)
{
    return writer.write<int64_t>(value);
}

inline Result<int64_t>
SerializationTraits<int64_t>::deserialize(
    PacketReader& reader)
{
    return reader.read<int64_t>();
}

//==============================================================================
// C Array
//==============================================================================

template<typename T, std::size_t N>
template<std::size_t Capacity>
Result<void>
SerializationTraits<T[N]>::serialize(
    PacketWriter<Capacity>& writer,
    const T (&value)[N])
{
    for (std::size_t i = 0; i < N; ++i)
    {
        auto result = writer.writeObject(value[i]);

        if (!result)
        {
            return result;
        }
    }

    return {};
}

template<typename T, std::size_t N>
Result<std::array<T, N>>
SerializationTraits<T[N]>::deserialize(
    PacketReader& reader)
{
    std::array<T, N> value;

    for (auto& item : value)
    {
        auto result = reader.template readObject<T>();

        if (!result)
        {
            return Result<std::array<T, N>>(result.error());
        }

        item = result.value();
    }

    return value;
}

//==============================================================================
// std::pair
//==============================================================================

template<typename T1, typename T2>
template<std::size_t Capacity>
Result<void>
SerializationTraits<std::pair<T1, T2>>::serialize(
    PacketWriter<Capacity>& writer,
    const std::pair<T1, T2>& value)
{
    auto first = writer.writeObject(value.first);

    if (!first)
    {
        return first;
    }

    return writer.writeObject(value.second);
}

template<typename T1, typename T2>
Result<std::pair<T1, T2>>
SerializationTraits<std::pair<T1, T2>>::deserialize(
    PacketReader& reader)
{
    auto first = reader.template readObject<T1>();

    if (!first)
    {
        return Result<std::pair<T1, T2>>(first.error());
    }

    auto second = reader.template readObject<T2>();

    if (!second)
    {
        return Result<std::pair<T1, T2>>(second.error());
    }

    return std::make_pair(
        first.value(),
        second.value());
}

//==============================================================================
// Packet
//==============================================================================

template<std::size_t PacketCapacity>
template<std::size_t WriterCapacity>
Result<void>
SerializationTraits<
    Packet<PacketCapacity>
>::serialize(
    PacketWriter<WriterCapacity>& writer,
    const Packet<PacketCapacity>& value)
{
    return writer.writeBytes(
        value.data(),
        value.size());
}

template<std::size_t PacketCapacity>
Result<Packet<PacketCapacity>>
SerializationTraits<
    Packet<PacketCapacity>
>::deserialize(
    PacketReader& reader)
{
    Packet<PacketCapacity> packet;

    const auto remaining = reader.remaining();

    if (remaining > packet.capacity())
    {
        return Result<Packet<PacketCapacity>>(
            Error::BufferOverflow);
    }

    auto result = reader.readBytes(
        packet.data(),
        remaining);

    if (!result)
    {
        return Result<Packet<PacketCapacity>>(
            result.error());
    }

    packet.resize(remaining);

    return packet;
}

//==============================================================================
// PacketView
//==============================================================================

template<>
template<std::size_t Capacity>
inline Result<void>
SerializationTraits<PacketView>::serialize(
    PacketWriter<Capacity>& writer,
    const PacketView& value)
{
    return writer.writeBytes(
        value.data(),
        value.size());
}

inline Result<PacketView>
SerializationTraits<PacketView>::deserialize(
    PacketReader&)
{
    return Result<PacketView>(
        Error::UnsupportedOperation);
}

//==============================================================================
// Binary Serializable Detection
//==============================================================================

namespace detail
{

template<typename T>
struct IsBinarySerializable
    : std::false_type
{
};

template<>
struct IsBinarySerializable<uint8_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<int8_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<uint16_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<int16_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<uint32_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<int32_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<uint64_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<int64_t>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<float>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<double>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<bool>
    : std::true_type
{
};

template<>
struct IsBinarySerializable<char>
    : std::true_type
{
};

} // namespace detail

//==============================================================================
// Generic Binary Serialization
//==============================================================================

template<typename T>
template<std::size_t Capacity>
inline Result<void>
SerializeBinary(
    PacketWriter<Capacity>& writer,
    const T& value)
{
    static_assert(
        detail::IsBinarySerializable<T>::value,
        "Type is not binary serializable.");

    static_assert(
        std::is_trivially_copyable_v<T>,
        "Binary serialization requires trivially copyable types.");

    return writer.writeBytes(
        reinterpret_cast<const uint8_t*>(&value),
        sizeof(T));
}

template<typename T>
inline Result<T>
DeserializeBinary(
    PacketReader& reader)
{
    static_assert(
        detail::IsBinarySerializable<T>::value,
        "Type is not binary serializable.");

    static_assert(
        std::is_trivially_copyable_v<T>,
        "Binary serialization requires trivially copyable types.");

    T value{};

    auto result =
        reader.readBytes(
            reinterpret_cast<uint8_t*>(&value),
            sizeof(T));

    if (!result)
    {
        return Result<T>(result.error());
    }

    return value;
}

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    detail::IsBinarySerializable<uint8_t>::value);

static_assert(
    detail::IsBinarySerializable<uint16_t>::value);

static_assert(
    detail::IsBinarySerializable<uint32_t>::value);

static_assert(
    detail::IsBinarySerializable<float>::value);

static_assert(
    detail::IsBinarySerializable<double>::value);

static_assert(
    IsSerializable_v<uint8_t>);

static_assert(
    IsSerializable_v<std::array<uint8_t,16>>);

static_assert(
    IsSerializable_v<bool>);

static_assert(
    IsSerializable_v<char>);

} // namespace LoRaMesh

//==============================================================================
// Floating Point Byte Swap
//==============================================================================

[[nodiscard]]
inline float ByteSwap(float value) noexcept
{
    static_assert(sizeof(float) == sizeof(uint32_t));

    union
    {
        float    f;
        uint32_t u;
    } data{value};

    data.u = ByteSwap(data.u);

    return data.f;
}

[[nodiscard]]
inline double ByteSwap(double value) noexcept
{
    static_assert(sizeof(double) == sizeof(uint64_t));

    union
    {
        double   d;
        uint64_t u;
    } data{value};

    data.u = ByteSwap(data.u);

    return data.d;
}

//==============================================================================
// Generic ByteSwap
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr std::enable_if_t<
    std::is_integral_v<T>,
    T>
ByteSwapValue(T value) noexcept
{
    return ByteSwap(value);
}

template<typename T>
[[nodiscard]]
inline std::enable_if_t<
    std::is_floating_point_v<T>,
    T>
ByteSwapValue(T value) noexcept
{
    return ByteSwap(value);
}

//==============================================================================
// To Little Endian
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr T ToLittleEndian(T value) noexcept
{
    if constexpr (NativeEndian == Endian::Little)
    {
        return value;
    }
    else
    {
        return ByteSwapValue(value);
    }
}

//==============================================================================
// To Big Endian
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr T ToBigEndian(T value) noexcept
{
    if constexpr (NativeEndian == Endian::Big)
    {
        return value;
    }
    else
    {
        return ByteSwapValue(value);
    }
}

//==============================================================================
// From Little Endian
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr T FromLittleEndian(T value) noexcept
{
    if constexpr (NativeEndian == Endian::Little)
    {
        return value;
    }
    else
    {
        return ByteSwapValue(value);
    }
}

//==============================================================================
// From Big Endian
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr T FromBigEndian(T value) noexcept
{
    if constexpr (NativeEndian == Endian::Big)
    {
        return value;
    }
    else
    {
        return ByteSwapValue(value);
    }
}

//==============================================================================
// Generic Endian Conversion
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr T ConvertEndian(
    T value,
    Endian from,
    Endian to) noexcept
{
    if (from == to)
    {
        return value;
    }

    return ByteSwapValue(value);
}

//==============================================================================
// Endian Query
//==============================================================================

[[nodiscard]]
constexpr bool IsLittleEndian() noexcept
{
    return NativeEndian == Endian::Little;
}

[[nodiscard]]
constexpr bool IsBigEndian() noexcept
{
    return NativeEndian == Endian::Big;
}

[[nodiscard]]
constexpr bool NeedsByteSwap(
    Endian source,
    Endian destination) noexcept
{
    return source != destination;
}

//==============================================================================
// Generic Compile-Time Helpers
//==============================================================================

template<typename T>
[[nodiscard]]
constexpr T HostToNetwork(T value) noexcept
{
    return ToBigEndian(value);
}

template<typename T>
[[nodiscard]]
constexpr T NetworkToHost(T value) noexcept
{
    return FromBigEndian(value);
}

template<typename T>
[[nodiscard]]
constexpr T HostToLittle(T value) noexcept
{
    return ToLittleEndian(value);
}

template<typename T>
[[nodiscard]]
constexpr T LittleToHost(T value) noexcept
{
    return FromLittleEndian(value);
}

//==============================================================================
// Type Validation
//==============================================================================

template<typename T>
inline constexpr bool IsEndianConvertible_v =
    std::is_integral_v<T> ||
    std::is_floating_point_v<T>;

//==============================================================================
// Compile-Time Validation
//==============================================================================

static_assert(
    ByteSwap(uint16_t{0x1234}) == 0x3412);

static_assert(
    ByteSwap(uint32_t{0x12345678}) ==
    0x78563412UL);

static_assert(
    ByteSwap(uint64_t{0x1122334455667788ULL}) ==
    0x8877665544332211ULL);

static_assert(
    IsEndianConvertible_v<uint8_t>);

static_assert(
    IsEndianConvertible_v<uint16_t>);

static_assert(
    IsEndianConvertible_v<uint32_t>);

static_assert(
    IsEndianConvertible_v<uint64_t>);

static_assert(
    IsEndianConvertible_v<float>);

static_assert(
    IsEndianConvertible_v<double>);

static_assert(
    !NeedsByteSwap(
        Endian::Little,
        Endian::Little));

static_assert(
    NeedsByteSwap(
        Endian::Little,
        Endian::Big));

//==============================================================================
// End Namespace
//==============================================================================

} // namespace LoRaMesh