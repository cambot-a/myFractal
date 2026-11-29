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
#include <utility>

AFractalRenderer::AFractalRenderer(FractalFlags flags,
                                   const ScreenPortion &screenPortion,
                                   std::unique_ptr<ThreadPool> &&threadPool)
    : flags_(flags),
      screenPortion_(std::make_unique<ScreenPortion>(screenPortion)),
      threadPool_(std::move(threadPool))
{}
