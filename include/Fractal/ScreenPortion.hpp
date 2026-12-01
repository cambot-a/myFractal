/*
** EPITECH PROJECT, 2026
** ScreenPortion.hpp
** File description:
** ScreenPortion
*/

#ifndef SCREENPORTION_HPP_
    #define SCREENPORTION_HPP_
    #include <cstddef>
    #include <SFML/System/Vector2.hpp>
    #include "FractalArgs.hpp"

class ScreenPortion {
public:
    // sf::Vector2's constructor only stores two numbers and cannot throw
    // NOLINTBEGIN(cert-err58-cpp)
    static inline const sf::Vector2<std::size_t> MAX_FRAGMENT_SIZE{
        384U, 216U};
    // NOLINTEND(cert-err58-cpp)
    explicit ScreenPortion(const sf::Vector2<std::size_t> & ppmResolution);
    explicit ScreenPortion(const FractalArgs &flags);
    ScreenPortion(sf::Vector2<double> topLeft,
        sf::Vector2<double> bottomRight,
        sf::Vector2<std::size_t> ppmResolution);
    void runRenderer();
    [[nodiscard]] sf::Vector2<double> getTopLeft() const;
    [[nodiscard]] sf::Vector2<double> getBottomRight() const;
    [[nodiscard]] sf::Vector2<std::size_t> getPpmResolution() const;
private:
    sf::Vector2<double> topLeft_;
    sf::Vector2<double> bottomRight_;
    sf::Vector2<std::size_t> ppmResolution_;
};

#endif /* SCREENPORTION_HPP_ */
