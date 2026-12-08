/*
** EPITECH PROJECT, 2026
** AFractalRenderer.cpp
** File description:
** AFractalRenderer
*/

#include "Fractal/Renderer/AFractalRenderer.hpp"

#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"

#include <cstddef>
#include <memory>
#include <utility>

AFractalRenderer::AFractalRenderer(ScreenPortion screenPortion,
                                   std::size_t workerCount)
    : screenPortion_(std::move(screenPortion)),
      threadPool_(std::make_unique<ThreadPool>(workerCount))
{}

ScreenPortion &AFractalRenderer::getScreenPortion()
{
    return screenPortion_;
}

std::unique_ptr<ThreadPool> &AFractalRenderer::getThreadPool()
{
    return threadPool_;
}
