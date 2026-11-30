/*
** EPITECH PROJECT, 2026
** Render.cpp
** File description:
** Render
*/

#include "Fractal/Renderer/Render.hpp"

#include "StdEpitech.hpp"

#include <vector>
#include <cstdint>
#include <string>

Render::Render(std::vector<uint8_t> imageBytes)
    : imageBytes_(imageBytes)
{}

void Render::generatePPM(std::string /*filename*/)
{
    WARN_FEATURE; // todo : cat in filename the ppm in P6
}
