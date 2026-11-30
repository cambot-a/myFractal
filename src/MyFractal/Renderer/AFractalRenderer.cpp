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

#include <memory>
#include <utility>

AFractalRenderer::AFractalRenderer(FractalFlags flags,
                                   ScreenPortion screenPortion,
                                   std::size_t workerCount)
    : flags_(flags),
      screenPortion_(std::move(screenPortion)),
      threadPool_(std::make_shared<ThreadPool>(workerCount))
{}

const FractalFlags &AFractalRenderer::getFractalFlags() const
{
    return flags_;
}

const ScreenPortion &AFractalRenderer::getScreenPortion() const
{
    return screenPortion_;
}

std::shared_ptr<ThreadPool> AFractalRenderer::getThreadPool() const
{
    return threadPool_;
}
