/*
** EPITECH PROJECT, 2026
** Render.cpp
** File description:
** Render
*/

#include "Fractal/Renderer/Render.hpp"

#include "StdEpitech.hpp"
#include "Exceptions/FractalException.hpp"

#include <vector>
#include <cstdint>
#include <string>
#include <ostream>
#include <fstream>

Render::Render(std::vector<uint8_t> imageBytes,
    sf::Vector2<std::size_t> imageSize)
    : imageBytes_(imageBytes), imageSize_(imageSize)
{}

void Render::generatePPM(std::string filename)
{
    std::ofstream imageStream(filename + ".ppm",
        std::ios::trunc);
    std::size_t rgbIndex = 0;
    
    if (!imageStream) {
        throw FractalException("could not open image stream");
    }    
    imageStream << std::string(PPM_FORMAT) << "\n" << imageSize_.x << " "
        << imageSize_.y << " " << PPM_COLOR_DEPTH << "\n";
    for (std::uint8_t byte : imageBytes_) {
        imageStream << int(byte);
        if (rgbIndex == 2) {
            imageStream << "\n";
            rgbIndex = 0;
        } else {
            imageStream << " ";
        }
    }
    imageStream.close();
}
