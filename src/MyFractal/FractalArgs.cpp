/*
** EPITECH PROJECT, 2026
** FractalArgs.cpp
** File description:
** FractalArgs
*/

#include "Fractal/FractalArgs.hpp"

#include "Fractal/FractalFlags.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/ProgramArgs.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>

FractalArgs::FractalArgs(const ProgramArgs & /*programArgs*/)
    : centerOfFrame_(sf::Vector2<double>(0.0F, 0.0F)),
      ppmResolution_(sf::Vector2<std::size_t>(0U, 0U))
{
    WARN_FEATURE;  // todo: parse the command line args
}

FractalFlags FractalArgs::getFlags() const
{
    return flags_;
}

double FractalArgs::getZoom() const
{
    return zoom_;
}

sf::Vector2<double> FractalArgs::getCenterOfFrame() const
{
    return centerOfFrame_;
}

sf::Vector2<std::size_t> FractalArgs::getPpmResolution() const
{
    return ppmResolution_;
}

std::size_t FractalArgs::getThreadCount() const
{
    return threadCount_;
}
