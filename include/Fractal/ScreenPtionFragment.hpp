/*
** EPITECH PROJECT, 2026
** ScreenPtionFragment.hpp
** File description:
** ScreenPtionFragment
*/

#ifndef SCREENPTIONFRAGMENT_HPP_
    #define SCREENPTIONFRAGMENT_HPP_
    #include "Fractal/ScreenPortion.hpp"
    #include <cstdint>
    #include <vector>

class ScreenPtionFragment
{
public:
    ScreenPtionFragment(const ScreenPortion &screen, std::size_t index,
        std::size_t fragmentSize);
private:
    std::size_t fragmentSize_;
    std::size_t lineSize_;
    std::size_t lineIndex_;
    double pixelSize_;
    sf::Vector2<double> startCoord_;
    std::vector<std::size_t> renderedMemory_;
};

#endif /* SCREENPTIONFRAGMENT_HPP_ */