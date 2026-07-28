/******************************************************************************
 *
 * LoRaMeshSDK
 *
 * File        : Result.h
 * Description : Result type for error handling.
 *
 ******************************************************************************/

#pragma once

#include <type_traits>
#include <utility>

#include "Assert.h"
#include "Error.h"

namespace LoRaMesh
{

template<typename T>
class Result
{
public:

    [[nodiscard]]
    constexpr Result(T value) noexcept(std::is_nothrow_move_constructible_v<T>)
        : m_hasValue(true),
          m_error(Error::ok())
    {
        new (&m_storage.value) T(std::move(value));
    }

    [[nodiscard]]
    constexpr Result(Error error) noexcept
        : m_hasValue(false),
          m_error(error)
    {
    }

    [[nodiscard]]
    constexpr Result(ErrorCode code) noexcept
        : m_hasValue(code == ErrorCode::Success),
          m_error(ErrorDomain::General, code)
    {
    }

    [[nodiscard]]
    constexpr bool hasValue() const noexcept
    {
        return m_hasValue;
    }

    [[nodiscard]]
    constexpr bool hasError() const noexcept
    {
        return !m_hasValue;
    }

    [[nodiscard]]
    constexpr explicit operator bool() const noexcept
    {
        return hasValue();
    }

    [[nodiscard]]
    constexpr Error error() const noexcept
    {
        return m_error;
    }

    [[nodiscard]]
    constexpr T& value() noexcept
    {
        LM_ASSERT(hasValue());
        return m_storage.value;
    }

    [[nodiscard]]
    constexpr const T& value() const noexcept
    {
        LM_ASSERT(hasValue());
        return m_storage.value;
    }

    [[nodiscard]]
    constexpr T valueOr(const T& defaultValue) const noexcept
    {
        return hasValue() ? m_storage.value : defaultValue;
    }

    [[nodiscard]]
    constexpr T& operator*() noexcept
    {
        return value();
    }

    [[nodiscard]]
    constexpr const T& operator*() const noexcept
    {
        return value();
    }

private:

    union Storage
    {
        T value;
        Storage() {}
        ~Storage() {}
    };

    Storage m_storage{};
    Error m_error = Error::ok();
    bool m_hasValue = false;
};

template<>
class Result<void>
{
public:

    [[nodiscard]]
    constexpr Result() noexcept = default;

    [[nodiscard]]
    constexpr Result(Error error) noexcept
        : m_error(error)
    {
    }

    [[nodiscard]]
    constexpr Result(ErrorCode code) noexcept
        : m_error(ErrorDomain::General, code)
    {
    }

    [[nodiscard]]
    constexpr bool hasValue() const noexcept
    {
        return m_error.success();
    }

    [[nodiscard]]
    constexpr bool hasError() const noexcept
    {
        return !hasValue();
    }

    [[nodiscard]]
    constexpr explicit operator bool() const noexcept
    {
        return hasValue();
    }

    [[nodiscard]]
    constexpr Error error() const noexcept
    {
        return m_error;
    }

private:

    Error m_error = Error::ok();
};

} // namespace LoRaMesh
