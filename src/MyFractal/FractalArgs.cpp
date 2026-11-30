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
#include "Exceptions/FractalArgException.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <string>

FractalArgs::FractalArgs(const ProgramArgs & /*programArgs*/)
    : centerOfFrame_(sf::Vector2<double>(0.0F, 0.0F)),
      ppmResolution_(sf::Vector2<std::size_t>(0U, 0U))
{
    WARN_FEATURE;  // todo: parse the command line args
}

std::string FractalArgs::getFractalFlagValue(std::string flag) const
{
    auto flagItem = this->flags_.find(flag);

    if (flagItem == flags_.end()) {
        throw FractalArgException("FractalArgException: argument error");
    }
    return flagItem->second;
}

const FractalFlags &FractalArgs::getFlags() const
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
