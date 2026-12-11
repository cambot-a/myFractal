/*
** EPITECH PROJECT, 2026
** DequeArray.hpp
** File description:
** declaration of DequeArray, a fixed set of Chase-Lev deques ranked by load
*/

#ifndef DEQUEARRAY_HPP_
    #define DEQUEARRAY_HPP_
    #include "Fractal/ChaseLevDeque.hpp"
    #include <cstddef>
    #include <memory>
    #include <vector>
    #include <algorithm>

/**
 * @class DequeArray
 *
 * @brief A fixed number of Chase-Lev deques, with lookups of the least and
 * the most loaded one.
 *
 * The loads are read without locking while the deques are in use, so the
 * results are snapshots: the ranking may have changed by the time the caller
 * uses it.
 */
template <typename T>
class DequeArray {
public:
    /**
     * @throws std::invalid_argument when dequeCount is 0.
     */
    explicit DequeArray(std::size_t dequeCount)
    {
        if (dequeCount == 0) {
            throw std::invalid_argument("DequeArray: deque count must not be 0");
        }
        this->deques_.reserve(dequeCount);
        for (std::size_t i = 0; i < dequeCount; ++i) {
            this->deques_.emplace_back(std::make_unique<ChaseLevDeque<T>>());
        }
    }

    [[nodiscard]] std::size_t size() const
    {
        return this->deques_.size();
    }

    ChaseLevDeque<T> &operator[](std::size_t index)
    {
        return *this->deques_[index];
    }

    ChaseLevDeque<T> &getLeastLoaded()
    {
        return **std::ranges::min_element(
            this->deques_, {}, [](const auto &deque) { return deque->size(); });
    }

    ChaseLevDeque<T> &getMostLoaded()
    {
        return **std::ranges::max_element(
            this->deques_, {}, [](const auto &deque) { return deque->size(); });
    }
private:
    std::vector<std::unique_ptr<ChaseLevDeque<T>>> deques_;
};

#endif /* DEQUEARRAY_HPP_ */
