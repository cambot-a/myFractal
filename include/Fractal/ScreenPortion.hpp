/*
** EPITECH PROJECT, 2026
** ScreenPortion.hpp
** File description:
** ScreenPortion
*/

#ifndef SCREENPORTION_HPP_
    #define SCREENPORTION_HPP_
    #include <vector>
    #include <cstddef>
    #include "FractalArgs.hpp"

class ScreenPortion {
public:
    ScreenPortion(std::vector<std::size_t> ppmResolution);
    ScreenPortion(const FractalArgs &flags);
    void runRenderer();
private:
    std::vector<double> topLeft;
    std::vector<double> bottomRight;
    std::vector<std::size_t> ppmResolution;
};

#endif /* SCREENPORTION_HPP_ */