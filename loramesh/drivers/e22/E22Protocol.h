E22Protocol.h/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : E22Protocol.h
 *  Description : E22 protocol definitions.
 *
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "E22Registers.h"

namespace LoRaMesh::E22
{

//==============================================================================
// Frame Types
//==============================================================================

enum class FrameType : std::uint8_t
{
    ReadConfiguration,
    WriteConfiguration,
    WriteConfigurationPermanent,
    ReadVersion,
    Reset,
    UserData
};

//==============================================================================
// Version Information
//==============================================================================

struct VersionInfo
{
    std::uint8_t model = 0;
    std::uint8_t version = 0;
    std::uint8_t features = 0;
};

//==============================================================================
// Configuration Frame
//==============================================================================

struct ConfigurationFrame
{
    RegisterBlock registers;
};

//==============================================================================
// Maximum Frame Size
//==============================================================================

inline constexpr std::size_t MaxFrameSize = 32;

} // namespace LoRaMesh::E22