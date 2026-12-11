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
#include <vector>

ScreenPortion::ScreenPortion(const sf::Vector2<std::size_t> &ppmResolution)
    : ppmResolution_(ppmResolution),
      pixelSize_(
          MandleBrotShader::MAX_MANDLEBROT_DERIV * 2 /
          static_cast<double>(std::min(ppmResolution.x, ppmResolution.y)))
{
    bottomLeft_ = center_ - (getPortionSize() / 2.0);
    renderBuffer_.reserve(ppmResolution.x * ppmResolution.y * 3);
    throwIfCorrupted();
}

ScreenPortion::ScreenPortion(const ScreenPortion &portionToTranslate,
                             sf::Vector2<double> bottomLeft,
                             sf::Vector2<std::size_t> ppmResolution)
    : ScreenPortion(portionToTranslate, -1)
{
    bottomLeft_ = bottomLeft;
    ppmResolution_ = ppmResolution;
    center_ = bottomLeft_ + (getPortionSize() / 2.0);
}

ScreenPortion::ScreenPortion(const ScreenPortion &other, int buffSize)
    : bottomLeft_(other.bottomLeft_),
      ppmResolution_(other.ppmResolution_),
      pixelSize_(other.pixelSize_),
      center_(other.center_),
      iterCount_(other.iterCount_)
{
    if (buffSize != -1) {
        renderBuffer_.reserve(buffSize);
    }
}

ScreenPortion::ScreenPortion(const ScreenPortion &other)
    : bottomLeft_(other.bottomLeft_),
      ppmResolution_(other.ppmResolution_),
      pixelSize_(other.pixelSize_),
      center_(other.center_),
      renderBuffer_(other.renderBuffer_),
      iterCount_(other.iterCount_)
{
    renderBuffer_.reserve(ppmResolution_.x * ppmResolution_.y * 3);
}

ScreenPortion &ScreenPortion::operator=(const ScreenPortion &other)
{
    if (this != &other) {
        bottomLeft_ = other.bottomLeft_;
        ppmResolution_ = other.ppmResolution_;
        pixelSize_ = other.pixelSize_;
        center_ = other.center_;
        renderBuffer_ = other.renderBuffer_;
        iterCount_ = other.iterCount_;
        renderBuffer_.reserve(ppmResolution_.x * ppmResolution_.y * 3);
    }
    return *this;
}

void ScreenPortion::throwIfCorrupted() const
{
    const std::array values = {bottomLeft_.x, bottomLeft_.y, pixelSize_,
                               center_.x, center_.y};
    const bool isAllFinite = std::ranges::all_of(
        values, [](double value) { return std::isfinite(value); });
    if (!isAllFinite || pixelSize_ <= 0.0 || ppmResolution_.x == 0 ||
        ppmResolution_.y == 0) {
        throw FractalException("corrupted screenportion information");
    }
}

void ScreenPortion::applyZoom(double zoom)
{
    pixelSize_ /= zoom;
    bottomLeft_ = center_ - (getPortionSize() / 2.0);
    throwIfCorrupted();
}

void ScreenPortion::applyMove(sf::Vector2<double> move)
{
    center_ = center_ + move;
    bottomLeft_ = center_ - (getPortionSize() / 2.0);
    throwIfCorrupted();
}

void ScreenPortion::incrementIter(int increment)
{
    if (increment < 0 &&
        std::cmp_greater(
            -increment,
            iterCount_ -
                ScreenPortion::MandleBrotShader::MIN_MANDLEBROT_ITER)) {
        this->iterCount_ = ScreenPortion::MandleBrotShader::MIN_MANDLEBROT_ITER;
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

std::vector<std::uint8_t> ScreenPortion::MandleBrotShader::pixelShader(
    double /*real*/, double /*imaginary*/, double intensity)
{
    return {static_cast<std::uint8_t>(round(COLOR_DEPTH * intensity)), 0, 0};
}

std::vector<std::uint8_t> ScreenPortion::MandleBrotShader::renderPixel(
    sf::Vector2<double> coord, std::size_t iterCount)
{
    const std::complex<double> pixelValue(coord.x, coord.y);
    double pixelIntensity = 0.0F;
    std::complex<double> derivate(0, 0);
    std::size_t iterations = 0;

    while (abs(derivate) < MAX_MANDLEBROT_DERIV && iterations <= iterCount) {
        derivate = derivate * derivate + pixelValue;
        iterations++;
    }
    if (iterations < iterCount) {
        pixelIntensity =
            static_cast<double>(iterations) / static_cast<double>(iterCount);
    }
    return pixelShader(pixelValue.real(), pixelValue.imag(), pixelIntensity);
}

std::vector<std::uint8_t> ScreenPortion::MandleBrotShader::renderPixel(
    const ScreenPortion &portion, std::size_t imageX, std::size_t imageY)
{
    const sf::Vector2<double> pixelCoord(
        portion.bottomLeft_.x +
            (static_cast<double>(imageX) * portion.pixelSize_),
        portion.bottomLeft_.y +
            (static_cast<double>(imageY) * portion.pixelSize_));
    return ScreenPortion::MandleBrotShader::renderPixel(pixelCoord,
                                                        portion.iterCount_);
}

void ScreenPortion::MandleBrotShader::addPixelToBuffer(
    std::vector<std::uint8_t> &buffer, sf::Vector3<std::uint8_t> pixel)
{
    buffer.insert(buffer.end(), {pixel.x, pixel.y, pixel.z});
}

void ScreenPortion::runRenderer()
{
    renderBuffer_.clear();
    for (std::size_t yImg = 0; yImg < this->ppmResolution_.y; ++yImg) {
        for (std::size_t xImg = 0; xImg < this->ppmResolution_.x; ++xImg) {
            std::vector<std::uint8_t> renderedPixel =
                MandleBrotShader::renderPixel(*this, xImg, yImg);
            renderBuffer_.insert(renderBuffer_.end(), renderedPixel.begin(),
                                 renderedPixel.end());
        }
    }
}

sf::Vector2<double> ScreenPortion::getPortionSize() const
{
    return {static_cast<double>(ppmResolution_.x) * pixelSize_,
            static_cast<double>(ppmResolution_.y) * pixelSize_};
}

sf::Vector2<double> ScreenPortion::getBottomLeft() const
{
    return bottomLeft_;
}

sf::Vector2<std::size_t> ScreenPortion::getPpmResolution() const
{
    return ppmResolution_;
}

std::size_t ScreenPortion::getIterCount() const
{
    return iterCount_;
}

double ScreenPortion::getPixelSize() const
{
    return this->pixelSize_;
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
           << "    bottomLeft: " << screenPortion.bottomLeft_.x << ", "
           << screenPortion.bottomLeft_.y << '\n'
           << "    center: " << screenPortion.center_.x << ", "
           << screenPortion.center_.y << '\n'
           << "    pixelSize: " << screenPortion.pixelSize_ << '\n'
           << "    ppmResolution: " << screenPortion.ppmResolution_.x << " x "
           << screenPortion.ppmResolution_.y << '\n'
           << "    renderBuffer: " << screenPortion.renderBuffer_.size()
           << " bytes\n"
           << '}';
    return stream;
}
