/*
** EPITECH PROJECT, 2026
** DequePool.hpp
** File description:
** declaration of DequePool, the job deques shared by the pool's workers
*/

#ifndef DEQUEPOOL_HPP_
    #define DEQUEPOOL_HPP_
    #include "Fractal/ChaseLevDeque.hpp"
    #include "Fractal/DequeArray.hpp"
    #include <list>
    #include <atomic>
    #include "Fractal/JobCallback.hpp"

class DequePool
{
public:
    explicit DequePool(std::size_t poolSize);
    ~DequePool() = default;
    DequePool(const DequePool &) = delete;
    DequePool &operator=(const DequePool &) = delete;
    DequePool(DequePool &&) = delete;
    DequePool &operator=(DequePool &&) = delete;
    void push(JobCallback callback);
    std::optional<JobCallback *> pop(std::size_t dequeIndex);
    std::optional<JobCallback *> steal();
    bool isDone();
    bool isPoisoned();
    void poison();
    void clear();
private:
    std::list<std::unique_ptr<JobCallback>> allocatedCallbackPointers_;
    DequeArray<JobCallback *> deque_;
    std::atomic<bool> isPoisonned_{false};
};

#endif /* DEQUEPOOL_HPP_ */
