/*
** EPITECH PROJECT, 2026
** ScreenPtionFragment.hpp
** File description:
** ScreenPtionFragment
*/

#ifndef SCREENPTIONFRAGMENT_HPP_
    #define SCREENPTIONFRAGMENT_HPP_
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"
    #include <cstdint>
    #include <vector>

class ScreenPtionFragment
{
public:
    ScreenPtionFragment(const ScreenPortion &screen, std::size_t index,
        std::size_t fragmentSize);
    void renderFragment();
    std::vector<std::uint8_t> extractRenderedMemory();
private:
    std::size_t fragmentSize_;
    std::size_t lineSize_;
    std::size_t lineIndex_;
    double pixelSize_;
    sf::Vector2<double> startCoord_;
    std::vector<std::uint8_t> renderedMemory_; // pixel values (=length * 3)
    JobCallback callBack_;
};

#endif /* SCREENPTIONFRAGMENT_HPP_ */