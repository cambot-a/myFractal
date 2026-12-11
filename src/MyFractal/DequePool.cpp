/*
** EPITECH PROJECT, 2026
** DequePool.cpp
** File description:
** implementation of DequePool
*/

#include "Fractal/DequePool.hpp"

#include "Fractal/JobCallback.hpp"

#include <atomic>
#include <cstddef>
#include <memory>
#include <optional>
#include <utility>

DequePool::DequePool(std::size_t poolSize) : deque_(poolSize) {}

void DequePool::push(JobCallback callback)
{
    std::unique_ptr<JobCallback> callbackPtr =
        std::make_unique<JobCallback>(std::move(callback));

    this->deque_.getLeastLoaded().push(callbackPtr.get());
    this->allocatedCallbackPointers_.push_front(std::move(callbackPtr));
}

std::optional<JobCallback *> DequePool::pop(std::size_t dequeIndex)
{
    return this->deque_[dequeIndex].pop();
}

std::optional<JobCallback *> DequePool::steal()
{
    return this->deque_.getMostLoaded().steal();
}

bool DequePool::isDone()
{
    return (this->deque_.getMostLoaded().size() == 0);
}

void DequePool::poison()
{
    isPoisonned_.store(true);
}

bool DequePool::isPoisoned()
{
    return isPoisonned_.load();
}

void DequePool::clear()
{
    allocatedCallbackPointers_.clear();
}
