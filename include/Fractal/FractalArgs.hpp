/*
** EPITECH PROJECT, 2026
** FractalArgs.hpp
** File description:
** FractalArgs
*/

#ifndef FRACTALARGS_HPP_
    #define FRACTALARGS_HPP_
    #include "StdEpitech/TokenizedProgramArgs.hpp"
    #include <cstddef>
    #include <SFML/System/Vector2.hpp>
    #include <string>
    #include <vector>

class FractalArgs {
public:
    explicit FractalArgs(const TokenizedProgramArgs &programArgs);
    const std::vector<std::string> &getFractalFlagValue(
        const std::string &flag) const;
    [[nodiscard]] const ArgTokens &getFlags() const;
    [[nodiscard]] double getZoom() const;
    [[nodiscard]] sf::Vector2<double> getCenterOfFrame() const;
    [[nodiscard]] sf::Vector2<std::size_t> getPpmResolution() const;
    [[nodiscard]] std::size_t getThreadCount() const;
private:
    ArgTokens flags_;
    double zoom_{0.0F};
    sf::Vector2<double> centerOfFrame_;
    sf::Vector2<std::size_t> ppmResolution_;
    std::size_t threadCount_{0U};
};

#endif /* FRACTALARGS_HPP_ */