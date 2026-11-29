/*
** EPITECH PROJECT, 2026
** FractalArgs.cpp
** File description:
** FractalArgs
*/

#include "Fractal/FractalArgs.hpp"

#include "StdEpitech.hpp"
#include "StdEpitech/ProgramArgs.hpp"
#include "Fractal/FractalFlags.hpp"

#include <cstddef>
#include <vector>

FractalArgs::FractalArgs(const ProgramArgs & /*programArgs*/)
    : centerOfFrame_(std::vector<double>({0.0f, 0.0f})),
      ppmResolution_(std::vector<std::size_t>({0u, 0u}))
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

std::vector<double> FractalArgs::getCenterOfFrame() const
{
    return centerOfFrame_;
}

std::vector<std::size_t> FractalArgs::getPpmResolution() const
{
    return ppmResolution_;
}

std::size_t FractalArgs::getThreadCount() const
{
    return threadCount_;
}
