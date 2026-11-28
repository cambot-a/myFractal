/*
** EPITECH PROJECT, 2026
** AFractalRenderer.hpp
** File description:
** AFractalRenderer
*/

#ifndef FRACTALRENDERER_HPP_
    #define FRACTALRENDERER_HPP_
    #include "Fractal/FractalFlags.hpp"
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"
    #include <cstddef>
    #include <array>
    #include <utility>
    #include <functional>

class AFractalRenderer {
public:
    AFractalRenderer(FractalFlags &flags,
        ScreenPortion &screenPortion,
        ThreadPool &threadPool);
    virtual void runRenderer() = 0;
private:
    std::size_t _rendererType;
    FractalFlags &_flags;
    ScreenPortion &_screenPortion;
    ThreadPool &_threadPool;
};

#endif /* FRACTALRENDERER_HPP_ */
