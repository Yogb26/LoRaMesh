/******************************************************************************
 *
 *  LoRaMeshSDK
 *
 *  File        : Scheduler.h
 *  Description : Cooperative task scheduler.
 *
 ******************************************************************************/

#pragma once

#include <cstddef>
#include <cstdint>

#include "../base/FixedVector.h"
#include "../error/Error.h"
#include "../error/Result.h"

namespace LoRaMesh
{

//==============================================================================
// Task Types
//==============================================================================

using TaskId = std::uint16_t;

constexpr TaskId InvalidTaskId = 0;

enum class TaskState : std::uint8_t
{
    Disabled = 0,

    Ready,

    Running,

    Suspended
};

//==============================================================================
// ITask
//==============================================================================

class ITask
{
public:

    virtual ~ITask() = default;

    virtual void execute(
        std::uint32_t currentTime) noexcept = 0;
};

//==============================================================================
// Scheduled Task
//==============================================================================

struct ScheduledTask
{
    TaskId id = InvalidTaskId;

    const char* name = nullptr;

    ITask* task = nullptr;

    TaskState state = TaskState::Ready;

    std::uint32_t interval = 0;

    std::uint32_t lastRun = 0;

    bool periodic = true;

    std::uint8_t priority = 0;

    [[nodiscard]]
    constexpr bool valid() const noexcept
    {
        return
            id != InvalidTaskId &&
            task != nullptr &&
            name != nullptr;
    }

    [[nodiscard]]
    constexpr bool ready(
        std::uint32_t now) const noexcept
    {
        return
            state == TaskState::Ready &&
            (now - lastRun) >= interval;
    }
};

//==============================================================================
// Scheduler
//==============================================================================

template<std::size_t MaxTasks>
class Scheduler
{
public:

    using TaskList =
        FixedVector<ScheduledTask, MaxTasks>;

    //----------------------------------------------------------------------
    // Registration
    //----------------------------------------------------------------------

    Result<void> addTask(
        const ScheduledTask& task) noexcept;

    Result<void> removeTask(
        TaskId id) noexcept;

    //----------------------------------------------------------------------
    // Task Control
    //----------------------------------------------------------------------

    Result<void> enable(
        TaskId id) noexcept;

    Result<void> disable(
        TaskId id) noexcept;

    Result<void> suspend(
        TaskId id) noexcept;

    Result<void> resume(
        TaskId id) noexcept;

    //----------------------------------------------------------------------
    // Runtime
    //----------------------------------------------------------------------

    void update(
        std::uint32_t currentTime) noexcept;

    //----------------------------------------------------------------------
    // Accessors
    //----------------------------------------------------------------------

    [[nodiscard]]
    constexpr std::size_t size() const noexcept
    {
        return m_tasks.size();
    }

    [[nodiscard]]
    constexpr std::size_t capacity() const noexcept
    {
        return MaxTasks;
    }

    [[nodiscard]]
    constexpr bool empty() const noexcept
    {
        return m_tasks.empty();
    }

private:

    TaskList m_tasks;
};

template<std::size_t MaxTasks>
Result<void> Scheduler<MaxTasks>::addTask(
    const ScheduledTask& task) noexcept
{
    if (!task.valid())
    {
        return Error::InvalidArgument;
    }

    for (const auto& existing : m_tasks)
    {
        if (existing.id == task.id)
        {
            return Error::AlreadyExists;
        }
    }

    if (!m_tasks.push_back(task))
    {
        return Error::QueueFull;
    }

    return {};
}

template<std::size_t MaxTasks>
Result<void> Scheduler<MaxTasks>::removeTask(
    TaskId id) noexcept
{
    for (std::size_t i = 0; i < m_tasks.size(); ++i)
    {
        if (m_tasks[i].id == id)
        {
            m_tasks.erase(i);
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxTasks>
Result<void> Scheduler<MaxTasks>::enable(
    TaskId id) noexcept
{
    for (auto& task : m_tasks)
    {
        if (task.id == id)
        {
            task.state = TaskState::Ready;
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxTasks>
Result<void> Scheduler<MaxTasks>::disable(
    TaskId id) noexcept
{
    for (auto& task : m_tasks)
    {
        if (task.id == id)
        {
            task.state = TaskState::Disabled;
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxTasks>
Result<void> Scheduler<MaxTasks>::suspend(
    TaskId id) noexcept
{
    for (auto& task : m_tasks)
    {
        if (task.id == id)
        {
            task.state = TaskState::Suspended;
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxTasks>
Result<void> Scheduler<MaxTasks>::resume(
    TaskId id) noexcept
{
    for (auto& task : m_tasks)
    {
        if (task.id == id)
        {
            task.state = TaskState::Ready;
            return {};
        }
    }

    return Error::NotFound;
}

template<std::size_t MaxTasks>
void Scheduler<MaxTasks>::update(
    std::uint32_t currentTime) noexcept
{
    for (auto& task : m_tasks)
    {
        if (!task.valid() || !task.ready(currentTime))
        {
            continue;
        }

        task.state = TaskState::Running;
        task.task->execute(currentTime);
        task.lastRun = currentTime;
        task.state = TaskState::Ready;

        if (!task.periodic)
        {
            task.state = TaskState::Disabled;
        }
    }
}

} // namespace LoRaMesh