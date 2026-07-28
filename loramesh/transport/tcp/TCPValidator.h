#pragma once

#include "TCPConfig.h"

namespace LoRaMesh
{
namespace Transport
{

struct TCPValidator
{
    [[nodiscard]]
    static bool validate(const TCPConfig& config) noexcept
    {
        return config.isValid();
    }
};

} // namespace Transport
} // namespace LoRaMesh
