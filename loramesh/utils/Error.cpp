/******************************************************************************
 *
 *  LoRaMeshSDK
 *  Copyright (c) 2026
 *
 *  File        : Error.cpp
 *  Description : Error code string conversion.
 *
 ******************************************************************************/

#include "Error.h"

namespace LoRaMesh
{

namespace
{

struct ErrorEntry
{
    ErrorCode code;
    const char* text;
};

constexpr ErrorEntry ErrorTable[] =
{
    //--------------------------------------------------------------------------
    // Success
    //--------------------------------------------------------------------------

    { ErrorCode::None,                    "No Error" },

    //--------------------------------------------------------------------------
    // Generic
    //--------------------------------------------------------------------------

    { ErrorCode::Unknown,                 "Unknown Error" },
    { ErrorCode::InternalError,           "Internal Error" },
    { ErrorCode::InvalidArgument,         "Invalid Argument" },
    { ErrorCode::InvalidState,            "Invalid State" },
    { ErrorCode::NotImplemented,          "Not Implemented" },
    { ErrorCode::NotSupported,            "Not Supported" },

    //--------------------------------------------------------------------------
    // Memory
    //--------------------------------------------------------------------------

    { ErrorCode::OutOfMemory,             "Out Of Memory" },
    { ErrorCode::BufferOverflow,          "Buffer Overflow" },
    { ErrorCode::BufferUnderflow,         "Buffer Underflow" },
    { ErrorCode::BufferTooSmall,          "Buffer Too Small" },
    { ErrorCode::AlignmentError,          "Alignment Error" },

    //--------------------------------------------------------------------------
    // Packet
    //--------------------------------------------------------------------------

    { ErrorCode::InvalidPacket,           "Invalid Packet" },
    { ErrorCode::PacketTooLarge,          "Packet Too Large" },
    { ErrorCode::PacketTooSmall,          "Packet Too Small" },
    { ErrorCode::PacketMalformed,         "Malformed Packet" },
    { ErrorCode::PacketCorrupted,         "Corrupted Packet" },
    { ErrorCode::PacketDropped,           "Packet Dropped" },
    { ErrorCode::PacketDuplicate,         "Duplicate Packet" },

    //--------------------------------------------------------------------------
    // Serialization
    //--------------------------------------------------------------------------

    { ErrorCode::SerializationFailed,     "Serialization Failed" },
    { ErrorCode::DeserializationFailed,   "Deserialization Failed" },
    { ErrorCode::InvalidFormat,           "Invalid Format" },
    { ErrorCode::InvalidLength,           "Invalid Length" },
    { ErrorCode::InvalidVersion,          "Invalid Version" },

    //--------------------------------------------------------------------------
    // CRC
    //--------------------------------------------------------------------------

    { ErrorCode::CRCMismatch,             "CRC Mismatch" },
    { ErrorCode::ChecksumMismatch,        "Checksum Mismatch" },

    //--------------------------------------------------------------------------
    // Transport
    //--------------------------------------------------------------------------

    { ErrorCode::TransportUnavailable,    "Transport Unavailable" },
    { ErrorCode::TransportBusy,           "Transport Busy" },
    { ErrorCode::TransportDisconnected,   "Transport Disconnected" },
    { ErrorCode::TransportFailure,        "Transport Failure" },

    //--------------------------------------------------------------------------
    // UART / Radio
    //--------------------------------------------------------------------------

    { ErrorCode::UARTError,               "UART Error" },
    { ErrorCode::UARTTimeout,             "UART Timeout" },
    { ErrorCode::UARTOverflow,            "UART Overflow" },

    { ErrorCode::RadioFailure,            "Radio Failure" },
    { ErrorCode::RadioBusy,               "Radio Busy" },
    { ErrorCode::RadioTimeout,            "Radio Timeout" },
    { ErrorCode::RadioNotReady,           "Radio Not Ready" },

    //--------------------------------------------------------------------------
    // Network
    //--------------------------------------------------------------------------

    { ErrorCode::NetworkUnavailable,      "Network Unavailable" },
    { ErrorCode::RouteNotFound,           "Route Not Found" },
    { ErrorCode::DestinationUnreachable,  "Destination Unreachable" },
    { ErrorCode::InvalidAddress,          "Invalid Address" },
    { ErrorCode::DuplicateNode,           "Duplicate Node" },

    //--------------------------------------------------------------------------
    // Mesh
    //--------------------------------------------------------------------------

    { ErrorCode::MeshDisconnected,        "Mesh Disconnected" },
    { ErrorCode::NeighborTableFull,       "Neighbor Table Full" },
    { ErrorCode::RoutingTableFull,        "Routing Table Full" },

    //--------------------------------------------------------------------------
    // OTA
    //--------------------------------------------------------------------------

    { ErrorCode::OTAAlreadyRunning,       "OTA Already Running" },
    { ErrorCode::OTAInvalidImage,         "Invalid OTA Image" },
    { ErrorCode::OTAInvalidChunk,         "Invalid OTA Chunk" },
    { ErrorCode::OTAWriteFailed,          "OTA Write Failed" },
    { ErrorCode::OTAVerificationFailed,   "OTA Verification Failed" },
    { ErrorCode::OTATimeout,              "OTA Timeout" },
    { ErrorCode::OTAAborted,              "OTA Aborted" },

    //--------------------------------------------------------------------------
    // Storage
    //--------------------------------------------------------------------------

    { ErrorCode::StorageError,            "Storage Error" },
    { ErrorCode::StorageReadFailed,       "Storage Read Failed" },
    { ErrorCode::StorageWriteFailed,      "Storage Write Failed" },
    { ErrorCode::StorageEraseFailed,      "Storage Erase Failed" },
    { ErrorCode::StorageFull,             "Storage Full" },

    //--------------------------------------------------------------------------
    // Configuration
    //--------------------------------------------------------------------------

    { ErrorCode::ConfigNotFound,          "Configuration Not Found" },
    { ErrorCode::ConfigInvalid,           "Invalid Configuration" },
    { ErrorCode::ConfigReadFailed,        "Configuration Read Failed" },
    { ErrorCode::ConfigWriteFailed,       "Configuration Write Failed" },

    //--------------------------------------------------------------------------
    // Timing
    //--------------------------------------------------------------------------

    { ErrorCode::Timeout,                 "Timeout" },
    { ErrorCode::Busy,                    "Busy" },

    //--------------------------------------------------------------------------
    // Security
    //--------------------------------------------------------------------------

    { ErrorCode::AuthenticationFailed,    "Authentication Failed" },
    { ErrorCode::AuthorizationFailed,     "Authorization Failed" },
    { ErrorCode::EncryptionFailed,        "Encryption Failed" },
    { ErrorCode::DecryptionFailed,        "Decryption Failed" },
    { ErrorCode::InvalidSignature,        "Invalid Signature" },

    //--------------------------------------------------------------------------
    // User
    //--------------------------------------------------------------------------

    { ErrorCode::UserError,               "User Defined Error" }
};

} // anonymous namespace

const char* ToString(const ErrorCode error) noexcept
{
    for (const auto& entry : ErrorTable)
    {
        if (entry.code == error)
        {
            return entry.text;
        }
    }

    return "Unknown Error Code";
}

} // namespace LoRaMesh