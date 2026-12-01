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

ScreenShotRenderer::ScreenShotRenderer(ScreenPortion screenPortion,
                 std::size_t workerCount,
                 std::vector<std::string> fileName
                ) : AFractalRenderer::AFractalRenderer(
                    screenPortion, workerCount), fileName_("out")
{
    if (fileName.size() != 0) {
        fileName_ = fileName[0];
    }
}

void ScreenShotRenderer::runRenderer()
{
    FragmentedScreen screenFragment(this->getScreenPortion(),
        this->getThreadPool());
    Render imageRender = screenFragment.render();

    imageRender.generatePPM(this->fileName_);
}
