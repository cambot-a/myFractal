/*
** EPITECH PROJECT, 2026
** ScreenShotRenderer.cpp
** File description:
** ScreenShotRenderer
*/

#include "Fractal/Renderer/ScreenShotRenderer.hpp"

#include "Fractal/FragmentedScreen.hpp"
#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/Render.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "StdEpitech.hpp"

#include <cstddef>
#include <string>
#include <vector>

ScreenShotRenderer::~ScreenShotRenderer()
{
    WARN_FEATURE;  // todo: destroy the screenshot renderer
}

ScreenShotRenderer::ScreenShotRenderer(ScreenPortion screenPortion,
                                       std::size_t workerCount,
                                       std::vector<std::string> fileName)
    : AFractalRenderer::AFractalRenderer(screenPortion, workerCount)
{
    if (!fileName.empty()) {
        fileName_ = fileName[0];
    }
}

void ScreenShotRenderer::runRenderer()
{
    const FragmentedScreen screenFragment(this->getScreenPortion(),
                                          this->getThreadPool());
    Render imageRender = screenFragment.render();

    if (this->fileName_.empty()) {
        imageRender.generatePPM();
    } else {
        imageRender.generatePPM(this->fileName_);
    }
}
