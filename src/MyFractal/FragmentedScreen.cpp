/*
** EPITECH PROJECT, 2026
** FragmentedScreen.cpp
** File description:
** FragmentedScreen
*/

#include "Fractal/FragmentedScreen.hpp"

#include "Fractal/Renderer/Render.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"
#include "StdEpitech.hpp"

#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

std::vector<ScreenPortion> FragmentedScreen::fragmentScreen(
    const ScreenPortion &screen)
{
    WARN_FEATURE;  // todo: split the screen down to a MAX_FRAGMENT_SIZE
    return {screen};
}

FragmentedScreen::FragmentedScreen(const ScreenPortion &screen,
                                   std::shared_ptr<ThreadPool> threadPool)
    : screenFragments_(fragmentScreen(screen)),
      threadPool_(std::move(threadPool)),
      finalRenderSize_(screen.getPpmResolution())
{
    WARN_FEATURE;  // todo : push the work and wait until compleition (RAII)
}

Render FragmentedScreen::render()
{
    WARN_FEATURE;  // todo : blit screen portions in a Render object using index
    const std::vector<std::uint8_t> screenBuffer(
        this->finalRenderSize_.x * this->finalRenderSize_.y * 3, 0);
    screenFragments_[0].runRenderer();
    return screenFragments_[0].getRender();
}
