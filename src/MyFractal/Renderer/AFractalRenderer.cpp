/*
** EPITECH PROJECT, 2026
** AFractalRenderer.cpp
** File description:
** AFractalRenderer
*/

#include "Fractal/Renderer/AFractalRenderer.hpp"

#include "Fractal/FragmentedScreen.hpp"
#include "Fractal/Renderer/Render.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"

#include <cstddef>
#include <memory>
#include <utility>

AFractalRenderer::AFractalRenderer(ScreenPortion screenPortion,
                                   std::size_t workerCount)
    : fragmentedScreenPortion_(std::move(screenPortion)),
      threadPool_(std::make_unique<ThreadPool>(workerCount))
{}

Render AFractalRenderer::render()
{
    return this->fragmentedScreenPortion_.render(this->threadPool_);
}

FragmentedScreen &AFractalRenderer::getFragmentedScreenPortion()
{
    return fragmentedScreenPortion_;
}

std::unique_ptr<ThreadPool> &AFractalRenderer::getThreadPool()
{
    return threadPool_;
}
