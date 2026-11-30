/*
** EPITECH PROJECT, 2026
** ScreenShotRenderer.cpp
** File description:
** ScreenShotRenderer
*/

#include "Fractal/Renderer/ScreenShotRenderer.hpp"

#include "StdEpitech.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"
#include "Fractal/FragmentedScreen.hpp"

#include <cstddef>

ScreenShotRenderer::~ScreenShotRenderer()
{
    WARN_FEATURE;  // todo: destroy the screenshot renderer
}

ScreenShotRenderer::ScreenShotRenderer(FractalFlags flags,
                 ScreenPortion screenPortion,
                 std::size_t workerCount,
                 std::string fileName
                ) : AFractalRenderer::AFractalRenderer(
                    flags, screenPortion, workerCount), fileName_(fileName)
{}

void ScreenShotRenderer::runRenderer()
{
    FragmentedScreen screenFragment(this->getScreenPortion(),
        this->getThreadPool());
    Render imageRender = screenFragment.render();

    imageRender.generatePPM(this->fileName_);
}
