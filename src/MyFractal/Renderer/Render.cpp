/*
** EPITECH PROJECT, 2026
** Render.cpp
** File description:
** Render
*/

#include "Fractal/Renderer/Render.hpp"

#include "Exceptions/FractalException.hpp"

#include <SFML/System/Vector2.hpp>
#include <vector>
#include <cstdint>
#include <string>
#include <ostream>
#include <fstream>
#include <utility>
#include <ios>

Render::Render(std::vector<uint8_t> imageBytes,
    sf::Vector2<std::size_t> imageSize)
    : imageBytes_(std::move(imageBytes)), imageSize_(std::move(imageSize))
{}

void Render::generatePPM()
{
    generatePPM(std::string(defaultFilename));
}

void Render::generatePPM(const std::string &filename)
{
    std::ofstream imageStream(filename + ".ppm",
        std::ios::trunc);
    std::size_t rgbIndex = 0;
    
    if (!imageStream) {
        throw FractalException("could not open image stream");
    }    
    imageStream << std::string(PPM_FORMAT) << "\n" << imageSize_.x << " "
        << imageSize_.y << " " << PPM_COLOR_DEPTH << "\n";
    for (auto byte : imageBytes_) {
        imageStream << static_cast<int>(byte);
        if (rgbIndex == 2) {
            imageStream << "\n";
            rgbIndex = 0;
        } else {
            imageStream << " ";
        }
    }
    imageStream.close();
}
