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

#include <cstddef>
#include <string>
#include <utility>

ScreenShotRenderer::ScreenShotRenderer(ScreenPortion screenPortion,
                                       std::size_t workerCount,
                                       std::string fileName)
    : AFractalRenderer::AFractalRenderer(std::move(screenPortion), workerCount),
      fileName_(std::move(fileName))
{}

void ScreenShotRenderer::runRenderer()
{
    FragmentedScreen screenFragment(this->getScreenPortion(),
                                    this->getThreadPool());
    Render imageRender = screenFragment.render();

    if (this->fileName_.empty()) {
        imageRender.generatePPM();
    } else {
        imageRender.generatePPM(this->fileName_);
    }
}
