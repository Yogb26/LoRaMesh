#pragma once

#include "../utils/Platform.h"

namespace LoRaMesh
{
namespace Config
{

inline constexpr bool kIsEsp32 = IsESP();
inline constexpr bool kIsHost = IsDesktop();

} // namespace Config
} // namespace LoRaMesh
