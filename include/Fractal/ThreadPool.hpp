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
    ThreadPool(std::size_t workerCount);
    ~ThreadPool();
    void post(JobCallback &job);
    void join();
private:
};

#endif /* THREADPOOL_HPP_ */
