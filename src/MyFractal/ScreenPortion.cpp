/*
** EPITECH PROJECT, 2026
** ScreenPortion.cpp
** File description:
** ScreenPortion
*/

#include "Fractal/ScreenPortion.hpp"

#include "Exceptions/FractalException.hpp"
#include "Fractal/FractalArgs.hpp"
#include "Fractal/Renderer/Render.hpp"

#include <SFML/System/Vector2.hpp>
#include <SFML/System/Vector3.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <ostream>
#include <utility>

ScreenPortion::ScreenPortion(const sf::Vector2<std::size_t> &ppmResolution)
    : topRight_({MAX_MANDLEBROT_DERIV, MAX_MANDLEBROT_DERIV}),
      bottomLeft_({-(MAX_MANDLEBROT_DERIV), -(MAX_MANDLEBROT_DERIV)}),
      ppmResolution_(ppmResolution)
{
    const double aspectRatio = static_cast<double>(ppmResolution.x) /
                               static_cast<double>(ppmResolution.y);

    if (aspectRatio > 1.0F) {
        portionSize_.x *= aspectRatio;
        bottomLeft_.x = -(portionSize_.x / 2);
        topRight_.x = portionSize_.x / 2;
    } else {
        portionSize_.y /= aspectRatio;
        bottomLeft_.y = -(portionSize_.y / 2);
        topRight_.y = portionSize_.y / 2;
    }
    throwIfCorrupted();
}

ScreenPortion::ScreenPortion(sf::Vector2<double> topRight,
                             sf::Vector2<double> bottomLeft,
                             sf::Vector2<std::size_t> ppmResolution)
    : topRight_(topRight),
      bottomLeft_(bottomLeft),
      ppmResolution_(ppmResolution),
      portionSize_({topRight.x - bottomLeft.x, topRight.y - bottomLeft.y}),
      center_(bottomLeft.x + (portionSize_.x / 2),
              bottomLeft.y + (portionSize_.y / 2))
{
    renderBuffer_.reserve(ppmResolution.x * ppmResolution.y * 3);
    throwIfCorrupted();
}

void ScreenPortion::throwIfCorrupted() const
{
    const std::array values = {topRight_.x,   topRight_.y,    bottomLeft_.x,
                               bottomLeft_.y, portionSize_.x, portionSize_.y,
                               center_.x,     center_.y};
    const bool isAllFinite = std::ranges::all_of(
        values, [](double value) { return std::isfinite(value); });
    if (!isAllFinite || topRight_.x <= bottomLeft_.x ||
        topRight_.y <= bottomLeft_.y || ppmResolution_.x == 0 ||
        ppmResolution_.y == 0) {
        throw FractalException("corrupted screenportion information");
    }
}

void ScreenPortion::applyZoom(double zoom)
{
    portionSize_ = portionSize_ * (1.0F / zoom);

    topRight_ = {center_.x + (portionSize_.x / 2),
                 center_.y + (portionSize_.y / 2)};
    bottomLeft_ = {center_.x - (portionSize_.x / 2),
                   center_.y - (portionSize_.y / 2)};
    throwIfCorrupted();
}

void ScreenPortion::applyMove(sf::Vector2<double> move)
{
    center_ = center_ + move;

    topRight_ = {center_.x + (portionSize_.x / 2),
                 center_.y + (portionSize_.y / 2)};
    bottomLeft_ = {center_.x - (portionSize_.x / 2),
                   center_.y - (portionSize_.y / 2)};
    throwIfCorrupted();
}

void ScreenPortion::incrementIter(int increment)
{
    if (increment < 0 && std::cmp_greater(-increment, this->iterCount_)) {
        this->iterCount_ = MIN_MANDLEBROT_ITER;
    } else {
        this->iterCount_ += increment;
    }
}

ScreenPortion::ScreenPortion(const FractalArgs &flags)
    : ScreenPortion(flags.getPpmResolution())
{
    this->applyZoom(flags.getZoom());
    this->applyMove(flags.getCenterOfFrame());
}

sf::Vector3<std::uint8_t> ScreenPortion::pixelShader(double /*xCompleition*/,
                                                     double /*yCompleition*/,
                                                     double intensity)
{
    return {static_cast<std::uint8_t>(round(COLOR_DEPTH * intensity)), 0, 0};
}

sf::Vector3<std::uint8_t> ScreenPortion::renderPixel(std::size_t imageX,
                                                     std::size_t imageY) const
{
    const std::complex<double> pixelValue(
        this->bottomLeft_.x +
            (static_cast<double>(imageX) /
             static_cast<double>(ppmResolution_.x) * this->portionSize_.x),
        this->bottomLeft_.y +
            (static_cast<double>(imageY) /
             static_cast<double>(ppmResolution_.y) * this->portionSize_.y));
    double pixelIntensity = 0.0F;
    std::complex<double> derivate(0, 0);
    std::size_t iterations = 0;

    while (abs(derivate) < MAX_MANDLEBROT_DERIV && iterations <= iterCount_) {
        derivate = derivate * derivate + pixelValue;
        iterations++;
    }
    if (iterations < iterCount_) {
        pixelIntensity =
            static_cast<double>(iterations) / static_cast<double>(iterCount_);
    }
    return pixelShader(
        pixelValue.real() / static_cast<double>(ppmResolution_.x),
        pixelValue.imag() / static_cast<double>(ppmResolution_.y),
        pixelIntensity);
}

void ScreenPortion::addPixelToBuffer(sf::Vector3<std::uint8_t> pixel)
{
    renderBuffer_.insert(renderBuffer_.end(), {pixel.x, pixel.y, pixel.z});
}

void ScreenPortion::runRenderer()
{
    renderBuffer_.clear();
    for (std::size_t yImg = 0; yImg < this->ppmResolution_.y; ++yImg) {
        for (std::size_t xImg = 0; xImg < this->ppmResolution_.x; ++xImg) {
            addPixelToBuffer(renderPixel(xImg, yImg));
        }
    }
}

sf::Vector2<double> ScreenPortion::getTopRight() const
{
    return topRight_;
}

sf::Vector2<double> ScreenPortion::getPortionSize() const
{
    return this->portionSize_;
}

sf::Vector2<double> ScreenPortion::getBottomLeft() const
{
    return bottomLeft_;
}

sf::Vector2<std::size_t> ScreenPortion::getPpmResolution() const
{
    return ppmResolution_;
}

Render ScreenPortion::getRender() const
{
    return {this->renderBuffer_, this->ppmResolution_};
}

Render ScreenPortion::render()
{
    runRenderer();
    return getRender();
}

std::ostream &operator<<(std::ostream &stream,
                         const ScreenPortion &screenPortion)
{
    stream << "ScreenPortion {\n"
           << "    topRight: " << screenPortion.topRight_.x << ", "
           << screenPortion.topRight_.y << '\n'
           << "    bottomLeft: " << screenPortion.bottomLeft_.x << ", "
           << screenPortion.bottomLeft_.y << '\n'
           << "    center: " << screenPortion.center_.x << ", "
           << screenPortion.center_.y << '\n'
           << "    portionSize: " << screenPortion.portionSize_.x << " x "
           << screenPortion.portionSize_.y << '\n'
           << "    ppmResolution: " << screenPortion.ppmResolution_.x << " x "
           << screenPortion.ppmResolution_.y << '\n'
           << "    renderBuffer: " << screenPortion.renderBuffer_.size()
           << " bytes\n"
           << '}';
    return stream;
}
