/*
** EPITECH PROJECT, 2026
** Render.cpp
** File description:
** Render
*/

#include "Fractal/Renderer/Render.hpp"

#include "Exceptions/ImageWriteException.hpp"
#include "Fractal/ScreenPortion.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

Render::Render(std::vector<uint8_t> imageBytes,
               sf::Vector2<std::size_t> imageSize)
    : imageBytes_(std::move(imageBytes)), imageSize_(imageSize)
{}

const std::vector<uint8_t> &Render::getBytes() const
{
    return this->imageBytes_;
}

void Render::generatePPM()
{
    generatePPM(std::string(DEFAULT_FILENAME));
}

void Render::generatePPM(const std::string &filename)
{
    std::ofstream imageStream(filename + ".ppm", std::ios::trunc);
    std::size_t rgbIndex = 0;
    std::size_t globalIndex = 0;

    if (!imageStream) {
        throw ImageWriteException("could not open image stream");
    }
    imageStream << std::string(PPM_FORMAT) << "\n"
                << imageSize_.x << " " << imageSize_.y << " "
                << static_cast<unsigned int>(
                       ScreenPortion::MandleBrotShader::COLOR_DEPTH)
                << "\n";
    for (auto byte : imageBytes_) {
        imageStream << static_cast<int>(byte);
        if (rgbIndex == 2) {
            imageStream << "\n";
            rgbIndex = 0;
        } else {
            ++rgbIndex;
            imageStream << " ";
        }
        ++globalIndex;
    }
    for (; globalIndex < this->imageSize_.x * imageSize_.y * 3; ++globalIndex) {
        imageStream << static_cast<int>(PLACEHOLDER_COLOR.x);
        imageStream << " ";
        imageStream << static_cast<int>(PLACEHOLDER_COLOR.y);
        imageStream << " ";
        imageStream << static_cast<int>(PLACEHOLDER_COLOR.z);
        imageStream << "\n";
    }
    imageStream.close();
}
