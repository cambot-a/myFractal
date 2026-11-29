/*
** EPITECH PROJECT, 2026
** FractalRendererFactory.cpp
** File description:
** FractalRendererFactory
*/

#include "Fractal/Renderer/FractalRendererFactory.hpp"

#include "Fractal/FractalArgs.hpp"
#include "Fractal/FractalFlags.hpp"
#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/ScreenShotRenderer.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/ProgramArgs.hpp"

#include <memory>
#include <utility>

std::unique_ptr<AFractalRenderer> FractalRendererFactory::createRenderer(
    const ProgramArgs &programArgs)
{
    WARN_FEATURE;  // todo: examine the flag and return the associated renderer
    FractalFlags const flags = 0x0;
    FractalArgs const fractalArgs(programArgs);
    ScreenPortion const screenPortion(fractalArgs);
    std::unique_ptr<ThreadPool> threadPool =
        std::make_unique<ThreadPool>(fractalArgs.getThreadCount());
    return std::make_unique<ScreenShotRenderer>(flags, screenPortion,
                                                std::move(threadPool));
}
