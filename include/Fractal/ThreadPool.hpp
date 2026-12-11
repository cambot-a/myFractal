/*
** EPITECH PROJECT, 2026
** ThreadPool.hpp
** File description:
** ThreadPool
*/

#ifndef THREADPOOL_HPP_
    #define THREADPOOL_HPP_
    #include <cstddef>
    #include <functional>

using JobCallback = std::function<void()>;

class ThreadPool
{
public:
    explicit ThreadPool(std::size_t workerCount);
    ~ThreadPool();
    ThreadPool(const ThreadPool &threadPool) = delete;
    ThreadPool &operator=(const ThreadPool &threadPool) = delete;
    ThreadPool(ThreadPool &&threadPool) = delete;
    ThreadPool &operator=(ThreadPool &&threadPool) = delete;
    [[nodiscard]] bool isIdle() const;
    void waitForIdle() const;
    void post(const JobCallback &job);
    void join();
};

#endif /* THREADPOOL_HPP_ */
