/*
** EPITECH PROJECT, 2026
** ThreadPool.cpp
** File description:
** implementation of ThreadPool
*/

#include "Fractal/ThreadPool.hpp"

#include "StdEpitech.hpp"
#include "Fractal/DequePool.hpp"

#include <cstddef>
#include <memory>
#include <chrono>
#include <optional>
#include <thread>
#include <utility>

ThreadPool::ThreadPool(std::size_t workerCount) :
    chaseLevDeques_(std::make_unique<DequePool>(workerCount)),
    workerCount_(workerCount)
{
    workers_.reserve(workerCount);
}

void ThreadPool::post(const JobCallback &job)
{
    this->chaseLevDeques_->push(job);
}

void ThreadPool::join()
{
    for (auto &worker : this->workers_) {
        worker.join();
    }
}

bool ThreadPool::isIdle() const
{
    WARN_FEATURE;  // todo: check if the threadpool is idle
    return true;
}

void ThreadPool::waitForIdle() const
{
    WARN_FEATURE;  // todo: wait until the threadpool is idle
    this->chaseLevDeques_->clear();
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));
}

bool ThreadPool::PoolWorker::doJob()
{
    std::optional<JobCallback *> job = this->dequePool_->pop(this->dequeIndex_);

    if (!job) {
        job = this->dequePool_->steal();
    }
    if (job) {
        (*(job.value()))();
        return true;
    } else {
        return false;
    }
}

void ThreadPool::PoolWorker::poolWorkerJob()
{
    for (;;)
    {
        this->doJob();
    }
}

ThreadPool::PoolWorker::PoolWorker(std::shared_ptr<DequePool> chaseLevDeques,
    std::size_t dequeIndex) : dequeIndex_(dequeIndex),
        dequePool_(std::move(chaseLevDeques)),
        thread_(&ThreadPool::PoolWorker::poolWorkerJob, this)
{}

void ThreadPool::start()
{
    for (std::size_t i = 0; i < this->workerCount_; ++i) {
        workers_.emplace(workers_.end(), chaseLevDeques_, i);
    }
}

void ThreadPool::PoolWorker::join()
{
    this->thread_.join();
}
