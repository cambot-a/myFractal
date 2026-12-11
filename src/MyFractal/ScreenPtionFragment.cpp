/*
** EPITECH PROJECT, 2026
** ScreenPtionFragment.cpp
** File description:
** ScreenPtionFragment
*/

#include "Fractal/ScreenPtionFragment.hpp"

#include "Fractal/ScreenPortion.hpp"
#include "StdEpitech/Exceptions/FatalException.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

ScreenPtionFragment::ScreenPtionFragment(const ScreenPortion &screen,
                                         std::size_t index, std::size_t size)
    : fragmentSize_(size),
      lineSize_(screen.getPpmResolution().x),
      lineIndex_(index % lineSize_),
      lineRow_(index / lineSize_),
      pixelSize_(screen.getPixelSize()),
      startCoord_(screen.getBottomLeft()),
      iterCount_(screen.getIterCount())
{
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
    const ScreenPtionFragment &screenPtion)
    : itLineSize_(screenPtion.lineSize_),
      itLineIndex_(screenPtion.lineIndex_),
      itLineRow_(screenPtion.lineRow_),
      itPixelSize_(screenPtion.pixelSize_),
      itOrigin_(screenPtion.startCoord_),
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
        ++itLineRow_;
    } else {
        ++itLineIndex_;
    }
    ++itIndex_;
    return *this;
}

bool ScreenPtionFragment::ScreenPtionIt::isPortionEnd() const
{
    return (itSize_ <= itIndex_);
}

sf::Vector2<double> ScreenPtionFragment::ScreenPtionIt::getPixelCoords() const
{
    return {itOrigin_.x + (static_cast<double>(itLineIndex_) * itPixelSize_),
            itOrigin_.y + (static_cast<double>(itLineRow_) * itPixelSize_)};
}

void ScreenPtionFragment::renderFragment()
{
    for (ScreenPtionIt i({*this}); not(i.isPortionEnd()); ++i) {
        std::vector<std::uint8_t> renderedPixel =
            ScreenPortion::MandleBrotShader::renderPixel(i.getPixelCoords(),
                                                         this->iterCount_);
        this->renderedMemory_.insert(
            renderedMemory_.end(), renderedPixel.begin(), renderedPixel.end());
    }
}
