/*
** EPITECH PROJECT, 2026
** FragmentedScreen.cpp
** File description:
** FragmentedScreen
*/

#include "Fractal/FragmentedScreen.hpp"

#include "StdEpitech.hpp"
#include "Fractal/Renderer/Render.hpp"

#include <memory>
#include <utility>

std::vector<ScreenPortion> FragmentedScreen::fragmentScreen(
    const ScreenPortion &/*screen*/)
{
    WARN_FEATURE; // todo: split the screen down to a MAX_FRAGMENT_SIZE
    return {};
}

FragmentedScreen::FragmentedScreen(const ScreenPortion &screen,
    std::shared_ptr<ThreadPool> threadPool)
    : screenFragments_(fragmentScreen(screen)),
        threadPool_(std::move(threadPool))
{
    WARN_FEATURE;  // todo : push the work and wait until compleition (RAII)
}

Render FragmentedScreen::render() const
{
    WARN_FEATURE;  // todo : blit screen portions in a Render object using index
    return Render({});
}
