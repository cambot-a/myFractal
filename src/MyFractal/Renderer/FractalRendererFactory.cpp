/*
** EPITECH PROJECT, 2026
** FractalRendererFactory.cpp
** File description:
** FractalRendererFactory
*/

#include "Fractal/Renderer/FractalRendererFactory.hpp"

#include "Fractal/FractalArgTokens.hpp"
#include "Fractal/FractalArgs.hpp"
#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/ScreenShotRenderer.hpp"
#include "Fractal/Renderer/WindowRenderer.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "StdEpitech/ProgramArgs.hpp"
#include "StdEpitech/TokenizedProgramArgs.hpp"

#include <cstddef>
#include <memory>
#include <string>

FlagTokenizerList FractalRendererFactory::createFlagTokenizers()
{
    return {
        FlagTokenizer(std::string(CENTER_FLAG_REGEX),
                      {std::string(DOUBLE_REGEX), std::string(DOUBLE_REGEX)}),
        FlagTokenizer(std::string(DESTSIZE_FLAG_REGEX),
                      {std::string(SIZE_T_REGEX), std::string(SIZE_T_REGEX)}),
        FlagTokenizer(std::string(ZOOM_FLAG_REGEX),
                      {std::string(DOUBLE_REGEX)}),
        FlagTokenizer(std::string(THREADS_FLAG_REGEX),
                      {std::string(SIZE_T_REGEX)}),
        FlagTokenizer(std::string(IMAGE_FLAG_REGEX),
                      {std::string(STRING_REGEX)})};
}

std::unique_ptr<AFractalRenderer> FractalRendererFactory::createRenderer(
    const ProgramArgs &programArgs)
{
    const TokenizedProgramArgs tokenizedProgramArgs(
        programArgs, ",=", createFlagTokenizers());
    FractalArgs const fractalArgs(tokenizedProgramArgs);
    std::size_t const threadCount = fractalArgs.getThreadCount();

    ScreenPortion const screenPortion(fractalArgs);
    if (tokenizedProgramArgs.getArgTokens().contains(
            std::string(IMAGE_FLAG_REGEX))) {
        return std::make_unique<ScreenShotRenderer>(screenPortion, threadCount,
                                                    fractalArgs.getImageName());
    }
    return std::make_unique<WindowRenderer>(screenPortion, threadCount);
}
