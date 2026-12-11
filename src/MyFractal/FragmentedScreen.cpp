/*
** EPITECH PROJECT, 2026
** FragmentedScreen.cpp
** File description:
** FragmentedScreen
*/

#include "Fractal/FragmentedScreen.hpp"

#include "Exceptions/FractalException.hpp"
#include "Fractal/Renderer/Render.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ScreenPtionFragment.hpp"
#include "Fractal/ThreadPool.hpp"

#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>
#include "Exceptions/FractalException.hpp"

std::vector<ScreenPtionFragment> FragmentedScreen::fragmentScreen(
    const ScreenPortion &screen)
{
    const sf::Vector2<std::size_t> &screenResolution =
        screen.getPpmResolution();
    const std::size_t screenPixelCount =
        screenResolution.x * screenResolution.y;
    if (MAX_FRAGMENT_SIZE == 0) {
        throw FractalException("division by zero");
    }
    const std::size_t fragmentCount =
        ceil(static_cast<double>(screenPixelCount) / MAX_FRAGMENT_SIZE);
    std::size_t fragmentRemainder = screenPixelCount % fragmentCount;
    const std::size_t fragmentSize = screenPixelCount / fragmentCount;
    std::size_t currentFragmentSize = 0;
    std::size_t fragmentIndex = 0;
    std::vector<ScreenPtionFragment> fragments = {};

    for (std::size_t i = 0; i < fragmentCount; ++i) {
        if (fragmentRemainder != 0) {
            currentFragmentSize = fragmentSize + 1;
            fragmentRemainder--;
        } else {
            currentFragmentSize = fragmentSize;
        }
        fragments.emplace_back(screen, fragmentIndex, currentFragmentSize);
        fragmentIndex += currentFragmentSize;
    }
    return fragments;
}

FragmentedScreen::FragmentedScreen(ScreenPortion &&screen)
    : finalRenderSize_(screen.getPpmResolution()), screen_(std::move(screen))
{}

Render FragmentedScreen::defragment()
{
    std::vector<std::uint8_t> renderBuffer = {};

    renderBuffer.reserve(this->finalRenderSize_.x * this->finalRenderSize_.y *
                         3);
    for (auto &fragment : screenFragments_) {
        std::vector<std::uint8_t> bufferFragment =
            fragment.extractRenderedMemory();
        if (bufferFragment.empty()) {
            throw FractalException("cannot defragment the screen");
        }
        renderBuffer.insert(renderBuffer.end(), bufferFragment.begin(),
                            bufferFragment.end());
    }
    return {std::move(renderBuffer), this->finalRenderSize_};
}

Render FragmentedScreen::render(std::unique_ptr<ThreadPool> &threadPool)
{
    reFragmentIfDirty();
    for (auto &fragment : this->screenFragments_) {
        threadPool->post([&fragment]() { fragment.renderFragment(); });
    }
    threadPool->start();
    threadPool->waitForIdle();
    return this->defragment();
}

sf::Vector2<std::size_t> FragmentedScreen::getPpmResolution() const
{
    return this->screen_.getPpmResolution();
}

void FragmentedScreen::reFragmentIfDirty()
{
    if (dirty_) {
        dirty_ = false;
        screenFragments_ = fragmentScreen(screen_);
    }
}

void FragmentedScreen::applyZoom(double factor)
{
    this->screen_.applyZoom(factor);
    dirty_ = true;
}

void FragmentedScreen::incrementIter(int increment)
{
    this->screen_.incrementIter(increment);
    dirty_ = true;
}

sf::Vector2<double> FragmentedScreen::getPortionSize() const
{
    return this->screen_.getPortionSize();
}

void FragmentedScreen::applyMove(sf::Vector2<double> moveVector)
{
    this->screen_.applyMove(moveVector);
    dirty_ = true;
}
