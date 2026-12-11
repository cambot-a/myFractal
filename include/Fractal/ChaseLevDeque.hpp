/*
** EPITECH PROJECT, 2026
** ChaseLevDeque.hpp
** File description:
** declaration of ChaseLevDeque, a lock-free work-stealing deque
*/

#ifndef CHASELEVDEQUE_HPP_
    #define CHASELEVDEQUE_HPP_
    #include <memory>
    #include <atomic>
    #include <cstddef>
    #include <cstdint>
    #include <optional>
    #include <vector>

// T must be trivially copyable (store pointers / task handles).
template <typename T>
class ChaseLevDeque
{
public:
    static constexpr std::int64_t DEFAULT_ARRAY_CAPACITY = 1024L;
    static constexpr int DEFAULT_FALSE_SHARING_ALIGNAS = 64;

    explicit ChaseLevDeque(std::int64_t capacity = DEFAULT_ARRAY_CAPACITY)
            : array_(new Array(capacity))
    {}

    ~ChaseLevDeque()
    {
        delete array_.load();
    }

    ChaseLevDeque(const ChaseLevDeque &) = delete;

    ChaseLevDeque &operator=(const ChaseLevDeque &) = delete;

    ChaseLevDeque(ChaseLevDeque &&) = delete;

    ChaseLevDeque &operator=(ChaseLevDeque &&) = delete;

    // Owner thread only.
    void push(T item)
    {
        std::int64_t bottom = bottom_.load(std::memory_order_relaxed);
        std::int64_t top = top_.load(std::memory_order_acquire);
        Array *arrPtr = array_.load(std::memory_order_relaxed);
        if (bottom - top > arrPtr->capacity - 1){
            arrPtr = grow(arrPtr, bottom, top);
        }
        arrPtr->put(bottom, item);
        std::atomic_thread_fence(std::memory_order_release);
        bottom_.store(bottom + 1, std::memory_order_relaxed);
    }

    // Owner thread only.
    std::optional<T> pop()
    {
        std::int64_t bottom = bottom_.load(std::memory_order_relaxed) - 1;
        Array *array = array_.load(std::memory_order_relaxed);
        bottom_.store(bottom, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_seq_cst);
        std::int64_t top = top_.load(std::memory_order_relaxed);

        if (top > bottom) {  // Empty.
            bottom_.store(bottom + 1, std::memory_order_relaxed);
            return std::nullopt;
        }
        T item = array->get(bottom);
        if (top == bottom) {  // Last item: race against thieves.
            bool won = top_.compare_exchange_strong(
                    top, top + 1, std::memory_order_seq_cst,
                    std::memory_order_relaxed);
            bottom_.store(bottom + 1, std::memory_order_relaxed);
            if (!won) return std::nullopt;
        }
        return item;
    }

    // Any thread.
    std::optional<T> steal() {
        std::int64_t top = top_.load(std::memory_order_acquire);
        std::atomic_thread_fence(std::memory_order_seq_cst);
        std::int64_t bottom = bottom_.load(std::memory_order_acquire);
        if (top >= bottom) return std::nullopt;

        Array* array = array_.load(std::memory_order_acquire);
        T item = array->get(top);
        if (!top_.compare_exchange_strong(top, top + 1,
            std::memory_order_seq_cst, std::memory_order_relaxed)) {
            return std::nullopt;  // Lost to another thief or the owner.
        }
        return item;
    }

    // Any thread. Approximate: may be stale as soon as it is returned.
    [[nodiscard]] std::size_t size() const
    {
        const std::int64_t bottom = bottom_.load(std::memory_order_relaxed);
        const std::int64_t top = top_.load(std::memory_order_relaxed);

        return bottom > top ? static_cast<std::size_t>(bottom - top) : 0;
    }

private:
    struct Array {
        explicit Array(std::int64_t cap)
            : capacity(cap), mask(cap - 1), slots(new std::atomic<T>[cap])
        {}

        void put(std::int64_t i, T v)
        {
            slots[i & mask].store(v, std::memory_order_relaxed);
        }

        T get(std::int64_t i) const
        {
            return slots[i & mask].load(std::memory_order_relaxed);
        }
        std::int64_t capacity;
        std::int64_t mask;
        std::unique_ptr<std::atomic<T>[]> slots;
    };

    Array* grow(Array* old, std::int64_t b, std::int64_t t) {
        auto *bigger = new Array(old->capacity * 2);
        for (std::int64_t i = t; i < b; ++i) {
            bigger->put(i, old->get(i));
        }
        // A thief may still be reading `old`: retire it instead of deleting it.
        garbage_.emplace_back(old);
        array_.store(bigger, std::memory_order_release);
        return bigger;
    }
    alignas(DEFAULT_FALSE_SHARING_ALIGNAS) std::atomic<std::int64_t> top_{0};
    alignas(DEFAULT_FALSE_SHARING_ALIGNAS) std::atomic<std::int64_t> bottom_{0};
    alignas(DEFAULT_FALSE_SHARING_ALIGNAS) std::atomic<Array *> array_;
    std::vector<std::unique_ptr<Array>> garbage_;  // Owner only.
};

#endif /* CHASELEVDEQUE_HPP_ */