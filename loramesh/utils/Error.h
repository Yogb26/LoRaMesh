/******************************************************************************
 *
 *  LoRaMeshSDK
 *  Copyright (c) 2026
 *
 *  File        : Error.h
 *  Description : SDK error definitions.
 *
 ******************************************************************************/

#pragma once

#include <cstdint>

namespace LoRaMesh
{

/**
 * @brief SDK error codes.
 *
 * Every function that can fail returns either:
 *
 *     Result<T>
 *     ErrorCode
 *
 * ErrorCode::None always indicates success.
 */
enum class ErrorCode : std::uint16_t
{
    //----------------------------------------------------------------------
    // Success
    //----------------------------------------------------------------------

    None = 0,

    //----------------------------------------------------------------------
    // Generic Errors
    //----------------------------------------------------------------------

    Unknown,
    InternalError,
    InvalidArgument,
    InvalidState,
    NotImplemented,
    NotSupported,

    //----------------------------------------------------------------------
    // Memory Errors
    //----------------------------------------------------------------------

    OutOfMemory,
    BufferOverflow,
    BufferUnderflow,
    BufferTooSmall,
    AlignmentError,

    //----------------------------------------------------------------------
    // Packet Errors
    //----------------------------------------------------------------------

    InvalidPacket,
    PacketTooLarge,
    PacketTooSmall,
    PacketMalformed,
    PacketCorrupted,
    PacketDropped,
    PacketDuplicate,

    //----------------------------------------------------------------------
    // Serialization Errors
    //----------------------------------------------------------------------

    SerializationFailed,
    DeserializationFailed,
    InvalidFormat,
    InvalidLength,
    InvalidVersion,

    //----------------------------------------------------------------------
    // CRC / Checksum
    //----------------------------------------------------------------------

    CRCMismatch,
    ChecksumMismatch,

    //----------------------------------------------------------------------
    // Transport
    //----------------------------------------------------------------------

    TransportUnavailable,
    TransportBusy,
    TransportDisconnected,
    TransportFailure,

    //----------------------------------------------------------------------
    // UART / LoRa Driver
    //----------------------------------------------------------------------

    UARTError,
    UARTTimeout,
    UARTOverflow,

    RadioFailure,
    RadioBusy,
    RadioTimeout,
    RadioNotReady,

    //----------------------------------------------------------------------
    // Network
    //----------------------------------------------------------------------

    NetworkUnavailable,
    RouteNotFound,
    DestinationUnreachable,
    InvalidAddress,
    DuplicateNode,

    //----------------------------------------------------------------------
    // Mesh
    //----------------------------------------------------------------------

    MeshDisconnected,
    NeighborTableFull,
    RoutingTableFull,

    //----------------------------------------------------------------------
    // OTA
    //----------------------------------------------------------------------

    OTAAlreadyRunning,
    OTAInvalidImage,
    OTAInvalidChunk,
    OTAWriteFailed,
    OTAVerificationFailed,
    OTATimeout,
    OTAAborted,

    //----------------------------------------------------------------------
    // Storage
    //----------------------------------------------------------------------

    StorageError,
    StorageReadFailed,
    StorageWriteFailed,
    StorageEraseFailed,
    StorageFull,

    //----------------------------------------------------------------------
    // Configuration
    //----------------------------------------------------------------------

    ConfigNotFound,
    ConfigInvalid,
    ConfigReadFailed,
    ConfigWriteFailed,

    //----------------------------------------------------------------------
    // Timing
    //----------------------------------------------------------------------

    Timeout,
    Busy,

    //----------------------------------------------------------------------
    // Security
    //----------------------------------------------------------------------

    AuthenticationFailed,
    AuthorizationFailed,
    EncryptionFailed,
    DecryptionFailed,
    InvalidSignature,

    //----------------------------------------------------------------------
    // User Reserved
    //----------------------------------------------------------------------

    UserError = 60000
};

/**
 * @brief Returns true if the error represents success.
 *
 * @param error Error code.
 *
 * @return true if success.
 */
constexpr bool IsSuccess(ErrorCode error) noexcept
{
    return error == ErrorCode::None;
}

/**
 * @brief Returns true if the error represents a failure.
 *
 * @param error Error code.
 *
 * @return true if failure.
 */
constexpr bool IsFailure(ErrorCode error) noexcept
{
    return error != ErrorCode::None;
}

/**
 * @brief Convert an ErrorCode to a human-readable string.
 *
 * This function is intended for debugging, logging, and diagnostics.
 *
 * @note The implementation is provided in Error.cpp.
 *
 * @param error Error code.
 *
 * @return Constant string describing the error.
 */
const char* ToString(ErrorCode error) noexcept;

} // namespace LoRaMesh