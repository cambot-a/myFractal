/*
** EPITECH PROJECT, 2026
** AFractalRenderer.hpp
** File description:
** AFractalRenderer
*/

#ifndef AFRACTALRENDERER_HPP_
    #define AFRACTALRENDERER_HPP_
    #include "Fractal/FractalFlags.hpp"
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"
    #include <cstddef>
    #include <array>
    #include <utility>
    #include <functional>
    #include <memory>

class AFractalRenderer {
public:
    AFractalRenderer(FractalFlags flags,
                     const ScreenPortion &screenPortion,
                     std::unique_ptr<ThreadPool> &&threadPool);
    virtual void runRenderer() = 0;
    virtual ~AFractalRenderer() = default;
protected:
    std::size_t rendererType_{SIZE_MAX};
    FractalFlags flags_;
    std::unique_ptr<ScreenPortion> screenPortion_;
    std::unique_ptr<ThreadPool> threadPool_;
};

#endif /* AFRACTALRENDERER_HPP_ */
