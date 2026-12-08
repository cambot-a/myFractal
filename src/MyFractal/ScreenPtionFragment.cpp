/*
** EPITECH PROJECT, 2026
** ScreenPtionFragment.cpp
** File description:
** ScreenPtionFragment
*/

#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ScreenPtionFragment.hpp"
#include "StdEpitech.hpp"

#include <utility>
#include <vector>

ScreenPtionFragment::ScreenPtionFragment(const ScreenPortion &screen,
    std::size_t index, std::size_t size) : fragmentSize_(size),
    lineSize_(screen.getPpmResolution().x),
    lineIndex_(index % lineSize_),
    pixelSize_(screen.getPixelSize()),
    startCoord_(screen.getBottomLeft()),
    renderedMemory_(fragmentSize_ * 3)
{}

std::vector<std::uint8_t> ScreenPtionFragment::extractRenderedMemory()
{
    std::vector<std::uint8_t> extractedRenderedMemory =
        std::move(renderedMemory_);
    renderedMemory_ = {};
    return extractedRenderedMemory;
}

void ScreenPtionFragment::renderFragment()
{
    WARN_FEATURE; // todo: fill the renderendmemory member
}
