#pragma once

#include "Limits.h"

namespace LoRaMesh
{
namespace Config
{

static_assert(MaxTransports > 0, "MaxTransports must be greater than zero.");
static_assert(MaxObservers > 0, "MaxObservers must be greater than zero.");
static_assert(MaxPacketSize >= 32, "Packet size too small.");
static_assert(MaxPayloadSize < MaxPacketSize, "Payload must fit inside packet.");

} // namespace Config
} // namespace LoRaMesh
