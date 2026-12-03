/*
** EPITECH PROJECT, 2026
** FractalArgs.cpp
** File description:
** FractalArgs
*/

#include "Fractal/FractalArgs.hpp"

#include "Fractal/FractalArgTokens.hpp"
#include "StdEpitech/Exceptions/CommandLineException.hpp"
#include "StdEpitech/NumberParser.hpp"
#include "StdEpitech/TokenizedProgramArgs.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

FractalArgs::FractalArgs(const TokenizedProgramArgs &programArgs)
    : flags_(programArgs.getArgTokens()), threadCount_(getDefaultThreadCount())
{
    if (programArgs.getProgramArguments().size() > 1) {
        throw CommandLineException("unexpected argument '" +
                                   programArgs.getProgramArguments()[1] + "'");
    }
    parseZoom();
    parseCenterOfFrame();
    parsePpmResolution();
    parseThreadCount();
    parseImageName();
}

std::size_t FractalArgs::getDefaultThreadCount()
{
    const unsigned int hardwareThreads = std::thread::hardware_concurrency();

    if (hardwareThreads == 0) {
        return DEFAULT_THREAD_COUNT_FALLBACK;
    }
    return hardwareThreads;
}

bool FractalArgs::hasFlag(std::string_view flagRegex) const
{
    return flags_.contains(std::string(flagRegex));
}

void FractalArgs::parseZoom()
{
    if (!hasFlag(ZOOM_FLAG_REGEX)) {
        return;
    }
    zoom_ = NumberParser::strToDouble(
        getFractalFlagValue(std::string(ZOOM_FLAG_REGEX))[0]);
    if (zoom_ <= 0.0) {
        throw CommandLineException("zoom must be > 0");
    }
}

void FractalArgs::parseCenterOfFrame()
{
    if (!hasFlag(CENTER_FLAG_REGEX)) {
        return;
    }
    const std::vector<std::string> &values =
        getFractalFlagValue(std::string(CENTER_FLAG_REGEX));
    centerOfFrame_ = {NumberParser::strToDouble(values[0]),
                      NumberParser::strToDouble(values[1])};
}

void FractalArgs::parsePpmResolution()
{
    if (!hasFlag(DESTSIZE_FLAG_REGEX)) {
        return;
    }
    const std::vector<std::string> &values =
        getFractalFlagValue(std::string(DESTSIZE_FLAG_REGEX));
    ppmResolution_ = {NumberParser::strToSizeCapped(values[0]),
                      NumberParser::strToSizeCapped(values[1])};
    if (ppmResolution_.x == 0 || ppmResolution_.y == 0) {
        throw CommandLineException("size must be > 0");
    }
}

void FractalArgs::parseThreadCount()
{
    if (!hasFlag(THREADS_FLAG_REGEX)) {
        return;
    }
    threadCount_ = NumberParser::strToSizeCapped(
        getFractalFlagValue(std::string(THREADS_FLAG_REGEX))[0]);
    if (threadCount_ == 0) {
        throw CommandLineException("threads must be > 0");
    }
}

const std::string &FractalArgs::getImageName() const
{
    return imageFileName_;
}

void FractalArgs::parseImageName()
{
    if (!hasFlag(IMAGE_FLAG_REGEX)) {
        return;
    }
    imageFileName_ = getFractalFlagValue(std::string(IMAGE_FLAG_REGEX))[0];
}

const std::vector<std::string> &FractalArgs::getFractalFlagValue(
    const std::string &flag) const
{
    auto flagItem = this->flags_.find(flag);

    if (flagItem == flags_.end()) {
        throw CommandLineException("argument error");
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
