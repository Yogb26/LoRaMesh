/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : LogFormatter.h
 * Description : Generic log formatter.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"
#include "LogMessage.h"

namespace LoRaMesh
{

//==============================================================================
// Formatter Type
//==============================================================================

enum class LogFormat : std::uint8_t
{
    PlainText = 0,

    Json,

    Csv,

    Binary
};

//==============================================================================
// Formatter Interface
//==============================================================================

class ILogFormatter
{
public:

    virtual ~ILogFormatter() = default;

    [[nodiscard]]
    virtual Result<std::size_t>
    format(
        const LogMessage& message,
        char* buffer,
        std::size_t capacity) const noexcept = 0;

    [[nodiscard]]
    virtual LogFormat
    formatType() const noexcept = 0;

    [[nodiscard]]
    virtual const char*
    name() const noexcept = 0;
};

} // namespace LoRaMesh


namespace LoRaMesh
{

class PlainTextFormatter final :
    public ILogFormatter
{
public:

    [[nodiscard]]
    Result<std::size_t>
    format(
        const LogMessage& message,
        char* buffer,
        std::size_t capacity) const noexcept override;

    [[nodiscard]]
    constexpr LogFormat
    formatType() const noexcept override
    {
        return LogFormat::PlainText;
    }

    [[nodiscard]]
    constexpr const char*
    name() const noexcept override
    {
        return "PlainText";
    }
};

}