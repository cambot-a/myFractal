/*
** EPITECH PROJECT, 2026
** Threadpool.cpp
** File description:
** Threadpool
*/

#include "Fractal/ThreadPool.hpp"

#include "StdEpitech.hpp"

#include <cstddef>

ThreadPool::ThreadPool(std::size_t /*workerCount*/)
{
    WARN_FEATURE;  // todo: ThreadPool
}

ThreadPool::~ThreadPool()
{
    WARN_FEATURE;  // todo: ~ThreadPool
}

void ThreadPool::post(const JobCallback &job)
{
    WARN_FEATURE;  // todo: ThreadPool::post
    job();
}

void ThreadPool::join()
{
    WARN_FEATURE;  // todo: ThreadPool::join -> joins all threads
}

bool ThreadPool::isIdle() const
{
    WARN_FEATURE;  // todo: check if the threadpool is idle
    return true;
}

void ThreadPool::waitForIdle() const
{
    WARN_FEATURE;  // todo: wait until the threadpool is idle
}
