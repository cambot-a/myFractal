/*
** EPITECH PROJECT, 2026
** FractalArgs.hpp
** File description:
** FractalArgs
*/

#ifndef FRACTALARGS_HPP_
    #define FRACTALARGS_HPP_
    #include "StdEpitech/ProgramArgs.hpp"
    #include "Fractal/FractalFlags.hpp"
    #include <vector>
    #include <cstddef>

class FractalArgs {
public:
    explicit FractalArgs(const ProgramArgs &programArgs);
    [[nodiscard]] FractalFlags getFlags() const;
     [[nodiscard]] double getZoom() const;
    [[nodiscard]] std::vector<double> getCenterOfFrame() const;
     [[nodiscard]] std::vector<std::size_t> getPpmResolution() const;
     [[nodiscard]] std::size_t getThreadCount() const;
private:
    FractalFlags flags_{0X0};
    double zoom_{0.0F};
    std::vector<double> centerOfFrame_;
    std::vector<std::size_t> ppmResolution_;
    std::size_t threadCount_{0U};
};

#endif /* FRACTALARGS_HPP_ */