/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : IStream.h
 * Description : Generic byte stream interface.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../utils/Result.h"

namespace LoRaMesh
{

class IStream
{
public:

    virtual ~IStream() = default;

    [[nodiscard]]
    virtual Result<void>
    open() noexcept = 0;

    [[nodiscard]]
    virtual Result<void>
    close() noexcept = 0;

    [[nodiscard]]
    virtual Result<std::size_t>
    read(
        void* buffer,
        std::size_t size) noexcept = 0;

    [[nodiscard]]
    virtual Result<std::size_t>
    write(
        const void* buffer,
        std::size_t size) noexcept = 0;

    [[nodiscard]]
    virtual std::size_t
    available() const noexcept = 0;

    [[nodiscard]]
    virtual bool
    isOpen() const noexcept = 0;

    virtual void
    flush() noexcept = 0;
};

} // namespace LoRaMesh