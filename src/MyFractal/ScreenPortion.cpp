/*
** EPITECH PROJECT, 2026
** ScreenPortion.cpp
** File description:
** ScreenPortion
*/

#include "Fractal/ScreenPortion.hpp"

#include "Fractal/FractalArgs.hpp"
#include "StdEpitech.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>

ScreenPortion::ScreenPortion(const sf::Vector2<std::size_t> & /*ppmResolution*/)
{
    WARN_FEATURE;  // todo:
}

ScreenPortion::ScreenPortion(sf::Vector2<double> topLeft,
                             sf::Vector2<double> bottomRight,
                             sf::Vector2<std::size_t> ppmResolution)
    : topLeft_(topLeft),
      bottomRight_(bottomRight),
      ppmResolution_(ppmResolution)
{}

ScreenPortion::ScreenPortion(const FractalArgs &flags)
    : ppmResolution_(flags.getPpmResolution())
{
    WARN_FEATURE;  // todo:
}

void ScreenPortion::runRenderer()
{
    WARN_FEATURE;  // todo:
}

sf::Vector2<double> ScreenPortion::getTopLeft() const
{
    return topLeft_;
}

sf::Vector2<double> ScreenPortion::getBottomRight() const
{
    return bottomRight_;
}

sf::Vector2<std::size_t> ScreenPortion::getPpmResolution() const
{
    return ppmResolution_;
}
