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
#include <list>
#include <cmath>

// ScreenPortion FragmentedScreen::getQuad(const ScreenPortion &portion,
//     const sf::Vector2<std::size_t> &targetPortionSize,
//     const QuadSelect quadSelect)
// {
//     if (targetPortionSize.x == 0 || targetPortionSize.y == 0) {
//         throw FractalException("target screen quadrant size has surface of 0");
//     }
//     sf::Vector2<std::size_t> ptionPpmRes = portion.getPpmResolution();
//     sf::Vector2<double> portionCds = portion.getBottomLeft();

//     if (static_cast<double>(ptionPpmRes.x) /
//         static_cast<double>(targetPortionSize.x) >
//         static_cast<double>(ptionPpmRes.y) /
//         static_cast<double>(targetPortionSize.y)) {
//         if (quadSelect == FragmentedScreen::QuadSelect::QUAD1) {
//             ptionPpmRes.x = ceil(static_cast<double>(ptionPpmRes.x) / 2.0F);
//         } else {
//             ptionPpmRes.x = floor(static_cast<double>(ptionPpmRes.x) / 2.0F);
//             portionCds.x = portionCds.x + (portion.getPortionSize().x / 2.0);
//         }
//     } else {
//         if (quadSelect == FragmentedScreen::QuadSelect::QUAD1) {
//             ptionPpmRes.y = ceil(static_cast<double>(ptionPpmRes.y) / 2.0F);
//             portionCds.y = portionCds.y + (portion.getPortionSize().y / 2.0);
//         } else {
//             ptionPpmRes.y = floor(static_cast<double>(ptionPpmRes.y) / 2.0F);
//         }
//     }
//     return {portion, portionCds, ptionPpmRes};
// }

// std::list<ScreenPortion> FragmentedScreen::fragmentScreen(
//     const ScreenPortion &screen)
// {
//     sf::Vector2<std::size_t> portionSize = screen.getPpmResolution();

//     if (portionSize.x < MAX_FRAGMENT_SIZE.x &&
//         portionSize.y < MAX_FRAGMENT_SIZE.y) {
//         return {screen};
//     }
//     std::list<ScreenPortion> leftList = fragmentScreen(
//         getQuad(screen, MAX_FRAGMENT_SIZE,
//         FragmentedScreen::QuadSelect::QUAD1));
//     std::list<ScreenPortion> rightList = fragmentScreen(
//         getQuad(screen, MAX_FRAGMENT_SIZE,
//         FragmentedScreen::QuadSelect::QUAD2));
//     leftList.splice(leftList.end(), rightList);
//     return std::move(leftList);
// }

std::vector<ScreenPtionFragment> FragmentedScreen::fragmentScreen(
    const ScreenPortion &screen)
{
    const sf::Vector2<std::size_t> &screenResolution =
        screen.getPpmResolution();
    const std::size_t screenPixelCount =
        screenResolution.x * screenResolution.y;
    const std::size_t fragmentCount = screenPixelCount % MAX_FRAGMENT_SIZE;
    std::size_t fragmentRest = screenPixelCount - fragmentCount;
    std::size_t currentFragmentSize = 0;
    std::size_t fragmentIndex = 0;
    // std::vector<ScreenPtionFragment> fragments = {fragmentCount};
    std::vector<ScreenPtionFragment> fragments = {};

    for (std::size_t i = 0; i < fragmentCount; ++i) {
        if (fragmentRest != 0) {
            currentFragmentSize = MAX_FRAGMENT_SIZE;
            fragmentRest--;
        } else {
            currentFragmentSize = MAX_FRAGMENT_SIZE - 1;
        }
        fragments.emplace_back(screen, fragmentIndex, currentFragmentSize);
        fragmentIndex += currentFragmentSize;
    }
    return fragments;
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
    // const std::vector<std::uint8_t> screenBuffer(
        // this->finalRenderSize_.x * this->finalRenderSize_.y * 3, 0);
    // screenFragments_[0].runRenderer();
    // return screenFragments_[0].getRender();
    throw FractalException("cannot defragment the screen");
}
