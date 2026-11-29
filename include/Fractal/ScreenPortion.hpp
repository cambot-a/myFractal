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
    explicit ScreenPortion(const std::vector<std::size_t> & ppmResolution);
    explicit ScreenPortion(const FractalArgs &flags);
    void runRenderer();

private:
    std::vector<double> topLeft_;
    std::vector<double> bottomRight_;
    std::vector<std::size_t> ppmResolution_;
};

#endif /* SCREENPORTION_HPP_ */
