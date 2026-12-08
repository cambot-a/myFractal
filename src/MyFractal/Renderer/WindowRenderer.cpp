/*
** EPITECH PROJECT, 2026
** WindowRenderer.cpp
** File description:
** WindowRenderer
*/

#include "Fractal/Renderer/WindowRenderer.hpp"

#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/ScreenPortion.hpp"

#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowStyle.hpp>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

WindowRenderer::WindowRenderer(ScreenPortion screenPortion,
                               std::size_t workerCount)
    : AFractalRenderer(std::move(screenPortion), workerCount),
      window_(this->getVideoMode(), "myFractal",
              sf::Style::Titlebar | sf::Style::Close),
      keyActions_(
          {{sf::Keyboard::Left, [this]() { move(-(this->moveFactor_), 0.0); }},
           {sf::Keyboard::Right, [this]() { move(this->moveFactor_, 0.0); }},
           {sf::Keyboard::Up, [this]() { move(0.0, -(this->moveFactor_)); }},
           {sf::Keyboard::Down, [this]() { move(0.0, this->moveFactor_); }},
           {sf::Keyboard::Z, [this]() { zoom(this->zoomFactor_); }},
           {sf::Keyboard::S, [this]() { zoom(1 / this->zoomFactor_); }},
           {sf::Keyboard::G, [this]() { iter(this->iterIncrement_); }},
           {sf::Keyboard::T, [this]() { iter(-(this->iterIncrement_)); }},
           {sf::Keyboard::Escape, [this]() { window_.close(); }}})
{
    sf::Vector2<std::size_t> const winSize =
        this->getFragmentedScreenPortion().getPpmResolution();
    if (!texture_.create(winSize.x, winSize.y)) {
        throw std::runtime_error("could not create the window texture");
    }
    rgbaFrame_.reserve(winSize.x * winSize.y * 4);
    sprite_.setTexture(texture_);
    window_.setFramerateLimit(WINDOW_FRAMERATE);
    renderFrame();
}

sf::VideoMode WindowRenderer::getVideoMode()
{
    sf::Vector2<std::size_t> const winSize =
        this->getFragmentedScreenPortion().getPpmResolution();
    return {static_cast<unsigned>(winSize.x), static_cast<unsigned>(winSize.y)};
}

// SFML 2.6's sf::Event is a union by design: event.key is the only way to
// read the pressed key
// NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
void WindowRenderer::runRenderer()
{
    sf::Event event{};

    while (window_.isOpen()) {
        while (window_.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window_.close();
            } else if (event.type == sf::Event::KeyPressed) {
                handleKey(event.key.code);
            }
        }
        window_.clear();
        window_.draw(sprite_);
        window_.display();
    }
}
// NOLINTEND(cppcoreguidelines-pro-type-union-access)

void WindowRenderer::renderFrame()
{
    std::vector<std::uint8_t> rgbFrame =
        this->render().getBytes();
    rgbaFrame_.clear();
    for (std::size_t i = 0; i < rgbFrame.size(); i += 3) {
        rgbaFrame_.insert(rgbaFrame_.end(), {rgbFrame[i], rgbFrame[i + 1],
                                             rgbFrame[i + 2], OPAQUE_ALPHA});
    }
    texture_.update(rgbaFrame_.data());
    discardPendingEvents();
}

void WindowRenderer::discardPendingEvents()
{
    sf::Event event{};

    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }
    }
}

void WindowRenderer::move(double factorX, double factorY)
{
    sf::Vector2<double> moveVector =
        this->getFragmentedScreenPortion().getPortionSize();

    moveVector = {moveVector.x * factorX, moveVector.y * factorY};
    this->getFragmentedScreenPortion().applyMove(moveVector);
    renderFrame();
}

void WindowRenderer::zoom(double factor)
{
    this->getFragmentedScreenPortion().applyZoom(factor);
    renderFrame();
}

void WindowRenderer::iter(int increment)
{
    this->getFragmentedScreenPortion().incrementIter(increment);
    renderFrame();
}

void WindowRenderer::handleKey(sf::Keyboard::Key key)
{
    const auto action = keyActions_.find(key);

    if (action != keyActions_.end()) {
        action->second();
    }
}
