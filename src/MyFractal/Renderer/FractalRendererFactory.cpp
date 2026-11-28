/*
** EPITECH PROJECT, 2026
** FractalRendererFactory.cpp
** File description:
** FractalRendererFactory
*/

#include "Fractal/Renderer/FractalRendererFactory.hpp"
#include "Fractal/Renderer/ScreenShotRenderer.hpp"
#include "StdEpitech.hpp"

std::unique_ptr<AFractalRenderer> FractalRendererFactory::createRenderer(
    const ProgramArgs &programArgs)
{
    WARN_FEATURE; // todo: examine the flag and return the associated renderer
    FractalFlags flags = 0x0;
    FractalArgs fractalArgs(programArgs);
    ScreenPortion screenPortion(fractalArgs);
    ThreadPool threadPool(fractalArgs.threadCount);
    return std::make_unique<ScreenShotRenderer>(
        flags, screenPortion, threadPool);
}
