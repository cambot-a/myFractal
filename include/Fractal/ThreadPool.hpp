/*
** EPITECH PROJECT, 2026
** ThreadPool.hpp
** File description:
** declaration of ThreadPool, the workers that run the posted jobs
*/

#ifndef THREADPOOL_HPP_
    #define THREADPOOL_HPP_
    #include <cstddef>
    #include <functional>
    #include <memory>
    #include <thread>
    #include "Fractal/DequePool.hpp"
    #include "Fractal/JobCallback.hpp"
    // #include "Fractal/WorkProgressionTracker.hpp"
    #include <barrier>


class ThreadPool
{
public:
    explicit ThreadPool(std::size_t workerCount);
    ~ThreadPool();
    ThreadPool(const ThreadPool &threadPool) = delete;
    ThreadPool &operator=(const ThreadPool &threadPool) = delete;
    ThreadPool(ThreadPool &&threadPool) = delete;
    ThreadPool &operator=(ThreadPool &&threadPool) = delete;
    void waitForIdle();
    void post(const JobCallback &job);
    void start();
    void join();
private:
    class PoolWorker
    {
    public:
        PoolWorker(std::shared_ptr<DequePool> chaseLevDeques,
            std::size_t dequeIndex,
            std::shared_ptr<std::barrier<>> workBarrier);
        void join();
    private:
        void poolWorkerJob();
        bool doJob();
        std::size_t dequeIndex_;
        std::shared_ptr<DequePool> dequePool_;
        std::shared_ptr<std::barrier<>> workBarrier_;
        std::thread thread_;
    };
    std::shared_ptr<DequePool> chaseLevDeques_;
    std::vector<PoolWorker> workers_;
    std::size_t workerCount_;
    std::shared_ptr<std::barrier<>> workBarrier_;
    bool isIdle_{true};
};

#endif /* THREADPOOL_HPP_ */
