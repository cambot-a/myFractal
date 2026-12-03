/*
** EPITECH PROJECT, 2026
** FragmentedScreen.hpp
** File description:
** FragmentedScreen
*/

#ifndef FRAGMENTEDSCREEN_HPP_
    #define FRAGMENTEDSCREEN_HPP_
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"
    #include "Fractal/Renderer/Render.hpp"

    #include <vector>
    #include <cstddef>
    #include <cstdint>
    #include <memory>
    #include <SFML/System/Vector2.hpp>

class FragmentedScreen
{
public:
    FragmentedScreen(const ScreenPortion &screen,
        std::shared_ptr<ThreadPool> threadPool);
    [[nodiscard]] Render render();
private:
    // sf::Vector2's constructor only stores two numbers and cannot throw
    // NOLINTBEGIN(cert-err58-cpp)
    static inline const sf::Vector2<std::size_t> MAX_FRAGMENT_SIZE{
        384U, 216U};
    // NOLINTEND(cert-err58-cpp)
    static std::vector<ScreenPortion> fragmentScreen(
        const ScreenPortion &screen);
    std::vector<ScreenPortion> screenFragments_;
    std::shared_ptr<ThreadPool> threadPool_;
    sf::Vector2<std::size_t> finalRenderSize_;
};

#endif /* FRAGMENTEDSCREEN_HPP_ */