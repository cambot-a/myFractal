/*
** EPITECH PROJECT, 2026
** AFractalRenderer.cpp
** File description:
** AFractalRenderer
*/

#include "Fractal/Renderer/AFractalRenderer.hpp"

#include "Fractal/FractalFlags.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"
#include "StdEpitech.hpp"

AFractalRenderer::AFractalRenderer(FractalFlags &flags,
        ScreenPortion &screenPortion,
        ThreadPool &threadPool)
        : _rendererType(-1), _flags(flags), _screenPortion(screenPortion),
        _threadPool(threadPool)
{
}
