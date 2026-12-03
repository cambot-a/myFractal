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
      threadPool_(std::make_shared<ThreadPool>(workerCount))
{}

ScreenPortion &AFractalRenderer::getScreenPortion()
{
    return screenPortion_;
}

std::shared_ptr<ThreadPool> AFractalRenderer::getThreadPool() const
{
    return threadPool_;
}
