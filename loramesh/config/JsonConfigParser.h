/******************************************************************************
 * LoRaMeshSDK - JsonConfigParser.h
 * Minimal JSON parser for DeviceConfig (no external dependencies).
 ******************************************************************************/

#pragma once

#include "DeviceConfig.h"
#include "../base/Result.h"

namespace LoRaMesh
{

class JsonConfigParser
{
public:

    static Result<DeviceConfig> parse(const char* json) noexcept;

    static Result<void> applyPatch(DeviceConfig& config, const char* json) noexcept;

    [[nodiscard]]
    static Result<void> serialize(const DeviceConfig& config,
                                  char* buffer,
                                  std::size_t capacity) noexcept;
};

} // namespace LoRaMesh
