#pragma once

#include <cstdint>

namespace LoRaMesh
{

enum class DecoderState : uint8_t
{
    WaitSOF = 0,

    ReadLengthLow,
    ReadLengthHigh,

    ReadPayload,

    ReadCRCLow,
    ReadCRCHigh
};

}