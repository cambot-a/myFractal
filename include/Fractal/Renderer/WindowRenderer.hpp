/*
** EPITECH PROJECT, 2026
** WindowRenderer.hpp
** File description:
** WindowRenderer
*/

#ifndef WINDOWRENDERER_HPP_
    #define WINDOWRENDERER_HPP_

    #include "Fractal/Renderer/AFractalRenderer.hpp"
    #include "Fractal/ScreenPortion.hpp"

    #include <cstddef>
    #include <string>
    #include <vector>
    #include <SFML/Graphics.hpp>

class WindowRenderer final : public AFractalRenderer {
public:
    WindowRenderer(ScreenPortion screenPortion,
                     std::size_t workerCount);
    WindowRenderer(const WindowRenderer &renderer) = delete;
    WindowRenderer &operator=(
        const WindowRenderer &renderer) = delete;
    WindowRenderer(WindowRenderer &&renderer) = delete;
    WindowRenderer &operator=(WindowRenderer &&renderer) = delete;
    void runRenderer() override;
private:
    static constexpr double DEFAULT_ZOOM_FACTOR = 3.0;
    static constexpr double DEFAULT_MOVE_FACTOR = 0.4;
    static constexpr double DEFAULT_ITER_INCREMENT = 50;
    static constexpr double WINDOW_FRAMERATE = 60;
    void discardPendingEvents();
    void renderFrame();
    void move(double factorX, double factorY);
    void zoom(double factor);
    void iter(std::size_t increment);
    void handleKey(sf::Keyboard::Key key);
    sf::VideoMode getVideoMode();
    sf::RenderWindow window_;
    std::unordered_map<sf::Keyboard::Key, std::function<void()>> keyActions_;
    sf::Texture texture_;
    sf::Sprite sprite_;
    std::vector<std::uint8_t> rgbaFrame_;
    double zoomFactor_{DEFAULT_ZOOM_FACTOR};
    double moveFactor_{DEFAULT_MOVE_FACTOR};
    double iterIncrement_{DEFAULT_ITER_INCREMENT};
};

#endif /* WINDOWRENDERER_HPP_ */
