#pragma once

#include <cstddef>

namespace LoRaMesh
{
namespace Config
{

constexpr std::size_t MaxNodes = 64;
constexpr std::size_t MaxRoutes = 128;
constexpr std::size_t MaxTransports = 4;
constexpr std::size_t MaxObservers = 16;

constexpr std::size_t MaxPacketSize = 255;
constexpr std::size_t MaxPayloadSize = 220;

} // namespace Config
} // namespace LoRaMesh
