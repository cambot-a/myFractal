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
    explicit ScreenPortion(const sf::Vector2<std::size_t> & ppmResolution);
    explicit ScreenPortion(const FractalArgs &flags);
    void runRenderer();

private:
    sf::Vector2<double> topLeft_;
    sf::Vector2<double> bottomRight_;
    sf::Vector2<std::size_t> ppmResolution_;
};

#endif /* SCREENPORTION_HPP_ */
