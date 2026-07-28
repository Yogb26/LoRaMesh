/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  Copyright (c) 2026
 *
 *  File        : Result.h
 *  Description : Generic Result<T> implementation.
 *
 ******************************************************************************/

#pragma once

#include <new>
#include <type_traits>
#include <utility>

#include "Error.h"

namespace LoRaMesh
{

/**
 * @brief Represents either a value or an error.
 *
 * This class is similar to std::expected (C++23) but is implemented
 * for C++17 and embedded systems.
 *
 * No dynamic allocation.
 * No exceptions.
 * No RTTI.
 *
 * Example:
 *
 * Result<int> value = 10;
 *
 * if (value)
 * {
 *     Serial.println(value.value());
 * }
 *
 * Result<int> error = ErrorCode::Timeout;
 *
 * if (!error)
 * {
 *     LOG_ERROR(ToString(error.error()));
 * }
 */
template<typename T>
class [[nodiscard]] Result
{
public:

    using ValueType = T;

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    Result(const T& value)
        noexcept(std::is_nothrow_copy_constructible<T>::value)
        :
        m_hasValue(true)
    {
        new (&m_storage.value) T(value);
    }

    Result(T&& value)
        noexcept(std::is_nothrow_move_constructible<T>::value)
        :
        m_hasValue(true)
    {
        new (&m_storage.value) T(std::move(value));
    }

    Result(ErrorCode error) noexcept
        :
        m_hasValue(false)
    {
        m_storage.error = error;
    }

    //----------------------------------------------------------------------
    // Copy Constructor
    //----------------------------------------------------------------------

    Result(const Result& other)
        :
        m_hasValue(other.m_hasValue)
    {
        if (m_hasValue)
        {
            new (&m_storage.value) T(other.m_storage.value);
        }
        else
        {
            m_storage.error = other.m_storage.error;
        }
    }

    //----------------------------------------------------------------------
    // Move Constructor
    //----------------------------------------------------------------------

    Result(Result&& other)
        noexcept(std::is_nothrow_move_constructible<T>::value)
        :
        m_hasValue(other.m_hasValue)
    {
        if (m_hasValue)
        {
            new (&m_storage.value)
                T(std::move(other.m_storage.value));
        }
        else
        {
            m_storage.error = other.m_storage.error;
        }
    }

    //----------------------------------------------------------------------
    // Destructor
    //----------------------------------------------------------------------

    ~Result()
    {
        destroy();
    }

    //----------------------------------------------------------------------
    // Copy Assignment
    //----------------------------------------------------------------------

    Result& operator=(const Result& other)
    {
        if (this == &other)
        {
            return *this;
        }

        destroy();

        m_hasValue = other.m_hasValue;

        if (m_hasValue)
        {
            new (&m_storage.value)
                T(other.m_storage.value);
        }
        else
        {
            m_storage.error = other.m_storage.error;
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // Move Assignment
    //----------------------------------------------------------------------

    Result& operator=(Result&& other)
        noexcept(std::is_nothrow_move_assignable<T>::value)
    {
        if (this == &other)
        {
            return *this;
        }

        destroy();

        m_hasValue = other.m_hasValue;

        if (m_hasValue)
        {
            new (&m_storage.value)
                T(std::move(other.m_storage.value));
        }
        else
        {
            m_storage.error = other.m_storage.error;
        }

        return *this;
    }

    //----------------------------------------------------------------------
    // Query
    //----------------------------------------------------------------------

    /**
     * @brief Returns true if the Result contains a value.
     */
    [[nodiscard]]
    constexpr bool hasValue() const noexcept
    {
        return m_hasValue;
    }

    /**
     * @brief Returns true if the Result contains an error.
     */
    [[nodiscard]]
    constexpr bool hasError() const noexcept
    {
        return !m_hasValue;
    }

    /**
     * @brief Boolean conversion.
     */
    [[nodiscard]]
    constexpr explicit operator bool() const noexcept
    {
        return m_hasValue;
    }

    /**
     * @brief Returns the stored error.
     *
     * Returns ErrorCode::None when Result contains a value.
     */
    [[nodiscard]]
    constexpr ErrorCode error() const noexcept
    {
        return m_hasValue
            ? ErrorCode::None
            : m_storage.error;
    }

        //----------------------------------------------------------------------
    // Value Access
    //----------------------------------------------------------------------

    /**
     * @brief Returns a mutable reference to the stored value.
     *
     * @warning
     * Calling this function when Result contains an error is undefined
     * behavior. Always check hasValue() first.
     */
    [[nodiscard]]
    T& value() noexcept
    {
        return m_storage.value;
    }

    /**
     * @brief Returns a const reference to the stored value.
     */
    [[nodiscard]]
    const T& value() const noexcept
    {
        return m_storage.value;
    }

    /**
     * @brief Returns the stored value or the supplied default.
     */
    template<typename U>
    [[nodiscard]]
    T valueOr(U&& defaultValue) const
    {
        if (m_hasValue)
        {
            return m_storage.value;
        }

        return static_cast<T>(std::forward<U>(defaultValue));
    }

    //----------------------------------------------------------------------
    // Operators
    //----------------------------------------------------------------------

    [[nodiscard]]
    T& operator*() noexcept
    {
        return m_storage.value;
    }

    [[nodiscard]]
    const T& operator*() const noexcept
    {
        return m_storage.value;
    }

    [[nodiscard]]
    T* operator->() noexcept
    {
        return &m_storage.value;
    }

    [[nodiscard]]
    const T* operator->() const noexcept
    {
        return &m_storage.value;
    }

    //----------------------------------------------------------------------
    // Utility
    //----------------------------------------------------------------------

    /**
     * @brief Construct a new value in-place.
     */
    template<typename... Args>
    void emplace(Args&&... args)
    {
        destroy();

        new (&m_storage.value)
            T(std::forward<Args>(args)...);

        m_hasValue = true;
    }

    /**
     * @brief Exchanges two Result objects.
     */
    void swap(Result& other)
    {
        if (this == &other)
        {
            return;
        }

        Result temp(std::move(other));
        other = std::move(*this);
        *this = std::move(temp);
    }

    //----------------------------------------------------------------------
    // Comparison
    //----------------------------------------------------------------------

    [[nodiscard]]
    bool operator==(const Result& other) const
    {
        if (m_hasValue != other.m_hasValue)
        {
            return false;
        }

        if (!m_hasValue)
        {
            return m_storage.error ==
                   other.m_storage.error;
        }

        return m_storage.value ==
               other.m_storage.value;
    }

    [[nodiscard]]
    bool operator!=(const Result& other) const
    {
        return !(*this == other);
    }

private:

    //----------------------------------------------------------------------
    // Storage
    //----------------------------------------------------------------------

    union Storage
    {
        T value;
        ErrorCode error;

        Storage()
        {
        }

        ~Storage()
        {
        }
    };

    //----------------------------------------------------------------------
    // Helpers
    //----------------------------------------------------------------------

    void destroy()
    {
        if (m_hasValue)
        {
            m_storage.value.~T();
        }
    }

private:

    Storage m_storage;

    bool m_hasValue;

}; // class Result

/******************************************************************************
 *
 * Result<void> Specialization
 *
 ******************************************************************************/

template<>
class [[nodiscard]] Result<void>
{
public:

    //----------------------------------------------------------------------
    // Constructors
    //----------------------------------------------------------------------

    constexpr Result() noexcept :
        m_error(ErrorCode::None)
    {
    }

    constexpr Result(ErrorCode error) noexcept :
        m_error(error)
    {
    }

    //----------------------------------------------------------------------
    // Status
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool hasValue() const noexcept
    {
        return m_error == ErrorCode::None;
    }

    [[nodiscard]]
    constexpr bool hasError() const noexcept
    {
        return m_error != ErrorCode::None;
    }

    [[nodiscard]]
    constexpr explicit operator bool() const noexcept
    {
        return hasValue();
    }

    //----------------------------------------------------------------------
    // Error
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr ErrorCode error() const noexcept
    {
        return m_error;
    }

    //----------------------------------------------------------------------
    // Utility
    //----------------------------------------------------------------------

    constexpr void reset() noexcept
    {
        m_error = ErrorCode::None;
    }

    constexpr void setError(ErrorCode error) noexcept
    {
        m_error = error;
    }

    //----------------------------------------------------------------------
    // Comparison
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr bool operator==(const Result& other) const noexcept
    {
        return m_error == other.m_error;
    }

    [[nodiscard]]
    constexpr bool operator!=(const Result& other) const noexcept
    {
        return m_error != other.m_error;
    }

private:

    ErrorCode m_error;

};

/******************************************************************************
 *
 * Helper Functions
 *
 ******************************************************************************/

/**
 * @brief Create a successful Result<void>.
 */
[[nodiscard]]
constexpr Result<void> Success() noexcept
{
    return Result<void>();
}

/**
 * @brief Create a failed Result<void>.
 */
[[nodiscard]]
constexpr Result<void> Failure(ErrorCode error) noexcept
{
    return Result<void>(error);
}

/******************************************************************************
 *
 * Factory Helpers
 *
 ******************************************************************************/

/**
 * @brief Creates a Result<T> from a value.
 */
template<typename T>
[[nodiscard]]
inline Result<typename std::decay<T>::type> MakeResult(T&& value)
{
    using Type = typename std::decay<T>::type;
    return Result<Type>(std::forward<T>(value));
}

/**
 * @brief Creates an error Result<T>.
 */
template<typename T>
[[nodiscard]]
inline Result<T> MakeError(ErrorCode error)
{
    return Result<T>(error);
}

/******************************************************************************
 *
 * Compile-Time Validation
 *
 ******************************************************************************/

static_assert(std::is_copy_constructible<Result<int>>::value,
              "Result<T> must be copy constructible.");

static_assert(std::is_move_constructible<Result<int>>::value,
              "Result<T> must be move constructible.");

static_assert(std::is_copy_assignable<Result<int>>::value,
              "Result<T> must be copy assignable.");

static_assert(std::is_move_assignable<Result<int>>::value,
              "Result<T> must be move assignable.");

static_assert(std::is_nothrow_destructible<Result<int>>::value,
              "Result<T> destructor must not throw.");

} // namespace LoRaMesh