/*
** EPITECH PROJECT, 2026
** FractalArgs.cpp
** File description:
** FractalArgs
*/

#include "Fractal/FractalArgs.hpp"
#include "StdEpitech.hpp"
#include <cstddef>

FractalArgs::FractalArgs(const ProgramArgs &/*programArgs*/)
    : flags(0x0),
    zoom(0.0f),
    centerOfFrame(std::vector<double>({0.0f, 0.0f})),
    ppmResolution(std::vector<std::size_t>({0u, 0u})),
    threadCount(0u)
{
    WARN_FEATURE; // todo: parse the command line args
}
