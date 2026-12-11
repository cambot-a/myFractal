/*
** EPITECH PROJECT, 2026
** ScreenPtionFragment.cpp
** File description:
** ScreenPtionFragment
*/

#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ScreenPtionFragment.hpp"
#include "StdEpitech/Exceptions/FatalException.hpp"

#include <utility>
#include <vector>
#include <cmath>

ScreenPtionFragment::ScreenPtionFragment(const ScreenPortion &screen,
    std::size_t index, std::size_t size, std::size_t iterCount) :
    fragmentSize_(size),
    lineSize_(screen.getPpmResolution().x),
    lineIndex_(index % lineSize_),
    pixelSize_(screen.getPixelSize()),
    startCoord_(screen.getBottomLeft()),
    iterCount_(iterCount)
{
    startCoord_.y += pixelSize_ * floor(index / lineSize_);
    renderedMemory_.reserve(fragmentSize_ * 3);
}

std::vector<std::uint8_t> ScreenPtionFragment::extractRenderedMemory()
{
    std::vector<std::uint8_t> extractedRenderedMemory =
        std::move(renderedMemory_);
    renderedMemory_ = {};
    return extractedRenderedMemory;
}

ScreenPtionFragment::ScreenPtionIt::ScreenPtionIt(
    const ScreenPtionFragment &screenPtion) :
    itLineSize_(screenPtion.lineSize_),
    itLineIndex_(screenPtion.lineIndex_),
    itPixelSize_(screenPtion.pixelSize_),
    itCoord_({screenPtion.startCoord_.x + screenPtion.pixelSize_ * itLineIndex_,
        screenPtion.startCoord_.y}),
    itIndex_(0),
    itSize_(screenPtion.fragmentSize_)
{}

ScreenPtionFragment::ScreenPtionIt &
ScreenPtionFragment::ScreenPtionIt::operator++()
{
    if (itSize_ <= itIndex_) {
        throw StdEpitech::FatalException(
            "incrementing portion position past its size");
    }
    if (itLineIndex_ == itLineSize_ - 1) {
        itLineIndex_ = 0;
        itCoord_.y += itPixelSize_;
        itCoord_.x -= itPixelSize_ * static_cast<double>(itLineSize_ - 1);
    } else {
        ++itLineIndex_;
        itCoord_.x += itPixelSize_;
    }
    ++itIndex_;
    return *this;
}

bool ScreenPtionFragment::ScreenPtionIt::isPortionEnd()
{
    return (itSize_ <= itIndex_);
}

sf::Vector2<double> ScreenPtionFragment::ScreenPtionIt::getPixelCoords()
{
    return itCoord_;
}

void ScreenPtionFragment::renderFragment()
{
    for (ScreenPtionIt i({*this}); not(i.isPortionEnd()); ++i) {
        std::vector<std::uint8_t> renderedPixel =
            ScreenPortion::MandleBrotShader::renderPixel(i.getPixelCoords(),
                this->iterCount_);
        this->renderedMemory_.insert(renderedMemory_.end(),
            renderedPixel.begin(), renderedPixel.end());
    }
}
