/*
** EPITECH PROJECT, 2026
** FractalArgs.hpp
** File description:
** FractalArgs
*/

#ifndef FRACTALARGS_HPP_
    #define FRACTALARGS_HPP_
    #include "StdEpitech/ProgramArgs.hpp"
    #include <vector>
    #include <cstddef>

class FractalArgs {
public:
    FractalArgs(const ProgramArgs &programArgs);
    char flags;
    double zoom;
    std::vector<double> centerOfFrame;
    std::vector<std::size_t> ppmResolution;
    std::size_t threadCount;
};

#endif /* FRACTALARGS_HPP_ */