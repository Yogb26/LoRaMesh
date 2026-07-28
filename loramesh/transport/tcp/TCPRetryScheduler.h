#pragma once

#include "../core/RetryScheduler.h"

namespace LoRaMesh
{

template<std::size_t Capacity = 8U>
using TCPRetryScheduler = RetryScheduler<Capacity>;

} // namespace LoRaMesh
