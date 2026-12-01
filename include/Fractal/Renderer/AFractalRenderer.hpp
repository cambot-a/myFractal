/*
** EPITECH PROJECT, 2026
** AFractalRenderer.hpp
** File description:
** AFractalRenderer
*/

#ifndef AFRACTALRENDERER_HPP_
    #define AFRACTALRENDERER_HPP_
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"
    #include <cstddef>
    #include <memory>

class AFractalRenderer {
public:
    AFractalRenderer(ScreenPortion screenPortion,
                     std::size_t workerCount);
    AFractalRenderer(const AFractalRenderer &renderer) = delete;
    AFractalRenderer &operator=(
        const AFractalRenderer &renderer) = delete;
    AFractalRenderer(AFractalRenderer &&renderer) = delete;
    AFractalRenderer &operator=(AFractalRenderer &&renderer) = delete;
    virtual void runRenderer() = 0;
    virtual ~AFractalRenderer() = default;
protected:
    [[nodiscard]] const ScreenPortion &getScreenPortion() const;
    [[nodiscard]] std::shared_ptr<ThreadPool> getThreadPool() const;
private:
    ScreenPortion screenPortion_;
    std::shared_ptr<ThreadPool> threadPool_;
};

#endif /* AFRACTALRENDERER_HPP_ */
