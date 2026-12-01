/*
** EPITECH PROJECT, 2026
** FractalRendererFactory.cpp
** File description:
** FractalRendererFactory
*/

#include "Fractal/Renderer/FractalRendererFactory.hpp"

#include "Fractal/FractalArgs.hpp"
#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/ScreenShotRenderer.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/ProgramArgs.hpp"
#include "StdEpitech/TokenizedProgramArgs.hpp"
#include "Fractal/FractalArgTokens.hpp"

#include <memory>
#include <utility>

std::unique_ptr<AFractalRenderer> FractalRendererFactory::createRenderer(
    const ProgramArgs &programArgs)
{
    WARN_FEATURE;  // todo: examine the flag and return the associated renderer
    TokenizedProgramArgs tokenizedProgramArgs(programArgs, ",=", fractalFlags);
    FractalArgs const fractalArgs(tokenizedProgramArgs);

    ScreenPortion const screenPortion(fractalArgs);
    return std::make_unique<ScreenShotRenderer>(screenPortion,
                                                fractalArgs.getThreadCount(),
                                                fractalArgs.getFractalFlagValue(
                                                    std::string(
                                                        IMAGE_FLAG_REGEX)));
}
