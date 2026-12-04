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
#include "Exceptions/FractalException.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>
#include <cmath>

ScreenPortion FragmentedScreen::getQuad(const ScreenPortion &portion,
    const sf::Vector2<std::size_t> &targetPortionSize,
    const QuadSelect quadSelect)
{
    if (targetPortionSize.x == 0 || targetPortionSize.y == 0) {
        throw FractalException("target screen quadrant size has surface of 0");
    }
    sf::Vector2<std::size_t> portionSize = portion.getPpmResolution();
    sf::Vector2<double> portionCds = portion.getBottomLeft();
    sf::Vector2<double> quadGridDims = {
        static_cast<double>(portionSize.x) /
        static_cast<double>(targetPortionSize.x),
        static_cast<double>(portionSize.y) /
        static_cast<double>(targetPortionSize.y)
    };
    if (quadGridDims.x > quadGridDims.y) {
        if (quadSelect == FragmentedScreen::QuadSelect::QUAD1) {
            portionSize.x = ceil(static_cast<double>(portionSize.x) / 2.0F);
        } else {
            portionSize.x = floor(static_cast<double>(portionSize.x) / 2.0F);
        }
    } else {
        if (quadSelect == FragmentedScreen::QuadSelect::QUAD1) {
            portionSize.y = ceil(static_cast<double>(portionSize.y) / 2.0F);
        } else {
            portionSize.y = floor(static_cast<double>(portionSize.y) / 2.0F);
        }
    }
    // sf::Vector2<std::size_t> gridCds = {quadIndex % };
    // sf::Vector2<double> quadTopRight = {gridQuadDims.x};
    // sf::Vector2<double> quadBottomLeft = {gridQuadDims.x};
}

std::vector<ScreenPortion> FragmentedScreen::fragmentScreen(
    const ScreenPortion &screen)
{
    sf::Vector2<std::size_t> portionSize = screen.getPpmResolution();

    if (portionSize.x > MAX_FRAGMENT_SIZE.x ||
        portionSize.y > MAX_FRAGMENT_SIZE.y) {
        fragmentScreen();
    }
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
