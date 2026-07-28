/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : Error.h
 *  Description : Compatibility error constants (maps to utils ErrorCode).
 *
 ******************************************************************************/

#pragma once

#include "../utils/Error.h"

namespace LoRaMesh
{
namespace Error
{

inline constexpr ErrorCode None = ErrorCode::None;
inline constexpr ErrorCode Unknown = ErrorCode::Unknown;
inline constexpr ErrorCode InternalError = ErrorCode::InternalError;
inline constexpr ErrorCode InvalidArgument = ErrorCode::InvalidArgument;
inline constexpr ErrorCode InvalidState = ErrorCode::InvalidState;
inline constexpr ErrorCode NotImplemented = ErrorCode::NotImplemented;
inline constexpr ErrorCode NotSupported = ErrorCode::NotSupported;
inline constexpr ErrorCode OutOfMemory = ErrorCode::OutOfMemory;
inline constexpr ErrorCode BufferOverflow = ErrorCode::BufferOverflow;
inline constexpr ErrorCode BufferUnderflow = ErrorCode::BufferUnderflow;
inline constexpr ErrorCode BufferTooSmall = ErrorCode::BufferTooSmall;
inline constexpr ErrorCode InvalidLength = ErrorCode::InvalidLength;
inline constexpr ErrorCode InvalidVersion = ErrorCode::InvalidVersion;
inline constexpr ErrorCode CRCError = ErrorCode::CRCMismatch;
inline constexpr ErrorCode InvalidFrame = ErrorCode::PacketMalformed;
inline constexpr ErrorCode UnsupportedVersion = ErrorCode::InvalidVersion;
inline constexpr ErrorCode UnsupportedOperation = ErrorCode::NotSupported;
inline constexpr ErrorCode NotFound = ErrorCode::ConfigNotFound;
inline constexpr ErrorCode AlreadyExists = ErrorCode::DuplicateNode;
inline constexpr ErrorCode QueueFull = ErrorCode::OutOfMemory;
inline constexpr ErrorCode QueueEmpty = ErrorCode::BufferUnderflow;
inline constexpr ErrorCode Timeout = ErrorCode::Timeout;
inline constexpr ErrorCode Busy = ErrorCode::Busy;

} // namespace Error
} // namespace LoRaMesh
