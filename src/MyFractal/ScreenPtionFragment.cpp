/*
** EPITECH PROJECT, 2026
** ScreenPtionFragment.cpp
** File description:
** ScreenPtionFragment
*/

#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ScreenPtionFragment.hpp"

ScreenPtionFragment::ScreenPtionFragment(const ScreenPortion &screen,
    std::size_t index, std::size_t size) : fragmentSize_(size),
    lineSize_(screen.getPpmResolution().x),
    lineIndex_(index % lineSize_),
    pixelSize_(screen.getPixelSize()),
    startCoord_(screen.getBottomLeft()),
    renderedMemory_(fragmentSize_)
{}
