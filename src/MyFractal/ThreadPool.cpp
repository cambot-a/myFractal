/*
** EPITECH PROJECT, 2026
** ThreadPool.cpp
** File description:
** implementation of ThreadPool
*/

#include "Fractal/ThreadPool.hpp"

#include "Fractal/DequePool.hpp"
#include "Fractal/JobCallback.hpp"

#include <barrier>
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <thread>
#include <utility>

ThreadPool::ThreadPool(std::size_t workerCount)
    : chaseLevDeques_(std::make_unique<DequePool>(workerCount)),
      workerCount_(workerCount),
      workBarrier_(std::make_shared<std::barrier<>>(workerCount + 1))
{
    workers_.reserve(workerCount);
    for (std::size_t i = 0; i < this->workerCount_; ++i) {
        workers_.emplace(workers_.end(), chaseLevDeques_, i, workBarrier_);
    }
}

void ThreadPool::post(const JobCallback &job)
{
    if (!this->isIdle_) {
        waitForIdle();
    }
    this->chaseLevDeques_->push(job);
}

void ThreadPool::join()
{
    this->chaseLevDeques_->poison();
    this->start();
    for (auto &worker : this->workers_) {
        worker.join();
    }
}

ThreadPool::~ThreadPool()
{
    join();
}

void ThreadPool::waitForIdle()
{
    if (this->isIdle_) {
        return;
    }
    this->workBarrier_->arrive_and_wait();
    this->chaseLevDeques_->clear();
    this->isIdle_ = true;
    // std::this_thread::sleep_for(std::chrono::milliseconds(5000));
}

bool ThreadPool::PoolWorker::doJob()
{
    std::optional<JobCallback *> job = this->dequePool_->pop(this->dequeIndex_);

    if (!job) {
        job = this->dequePool_->steal();
    }
    if (job) {
        std::invoke(*job.value());
        return true;
    }
    return !(this->dequePool_->isDone());
}

void ThreadPool::PoolWorker::poolWorkerJob()
{
    for (;;) {
        workBarrier_->arrive_and_wait();
        if (this->dequePool_->isPoisoned()) {
            break;
        }
        for (; this->doJob();) {
        }
        workBarrier_->arrive_and_wait();
    }
}

ThreadPool::PoolWorker::PoolWorker(std::shared_ptr<DequePool> chaseLevDeques,
                                   std::size_t dequeIndex,
                                   std::shared_ptr<std::barrier<>> workBarrier)
    : dequeIndex_(dequeIndex),
      dequePool_(std::move(chaseLevDeques)),
      workBarrier_(std::move(workBarrier)),
      thread_(&ThreadPool::PoolWorker::poolWorkerJob, this)
{}

void ThreadPool::start()
{
    if (this->isIdle_) {
        this->workBarrier_->arrive_and_wait();
    } else {
        waitForIdle();
        this->workBarrier_->arrive_and_wait();
    }
    this->isIdle_ = false;
}

void ThreadPool::PoolWorker::join()
{
    this->thread_.join();
}
