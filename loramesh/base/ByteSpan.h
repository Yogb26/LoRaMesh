/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : ByteSpan.h
 * Description : Convenient byte span aliases.
 *
 ******************************************************************************/

#pragma once

#include "Types.h"
#include "Span.h"

namespace LoRaMesh
{

using ByteSpan      = Span<Byte>;
using ConstByteSpan = Span<const Byte>;

} // namespace LoRaMesh