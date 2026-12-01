/*
** EPITECH PROJECT, 2026
** FractalArgs.cpp
** File description:
** FractalArgs
*/

#include "Fractal/FractalArgs.hpp"

#include "Exceptions/FractalArgException.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/TokenizedProgramArgs.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <string>
#include <vector>

FractalArgs::FractalArgs(const TokenizedProgramArgs &programArgs)
    : flags_(programArgs.getArgTokens()),
      centerOfFrame_(sf::Vector2<double>(0.0F, 0.0F)),
      ppmResolution_(sf::Vector2<std::size_t>(0U, 0U))
{
    WARN_FEATURE;  // todo: parse the command line args
}

const std::vector<std::string> &FractalArgs::getFractalFlagValue(
    const std::string &flag) const
{
    auto flagItem = this->flags_.find(flag);

    if (flagItem == flags_.end()) {
        throw FractalArgException("FractalArgException: argument error");
    }
    return flagItem->second;
}

const ArgTokens &FractalArgs::getFlags() const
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
