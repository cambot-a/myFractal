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
    #include <string_view>

class FractalArgs {
public:
    static constexpr double DEFAULT_ZOOM = 1.0;
    static constexpr double DEFAULT_CENTER_X = 0.0;
    static constexpr double DEFAULT_CENTER_Y = 0.0;
    static constexpr std::size_t DEFAULT_WIDTH = 1920U;
    static constexpr std::size_t DEFAULT_HEIGHT = 1080U;
    static constexpr std::size_t DEFAULT_THREAD_COUNT_FALLBACK = 1U;
    explicit FractalArgs(const TokenizedProgramArgs &programArgs);
    const std::vector<std::string> &getFractalFlagValue(
        const std::string &flag) const;
    [[nodiscard]] const ArgTokens &getFlags() const;
    [[nodiscard]] double getZoom() const;
    [[nodiscard]] sf::Vector2<double> getCenterOfFrame() const;
    [[nodiscard]] sf::Vector2<std::size_t> getPpmResolution() const;
    [[nodiscard]] std::size_t getThreadCount() const;
    [[nodiscard]] const std::string &getImageName() const;
private:
    static std::size_t getDefaultThreadCount();
    [[nodiscard]] bool hasFlag(std::string_view flagRegex) const;
    void parseZoom();
    void parseCenterOfFrame();
    void parsePpmResolution();
    void parseThreadCount();
    void parseImageName();
    ArgTokens flags_;
    double zoom_{DEFAULT_ZOOM};
    sf::Vector2<double> centerOfFrame_{DEFAULT_CENTER_X, DEFAULT_CENTER_Y};
    sf::Vector2<std::size_t> ppmResolution_{DEFAULT_WIDTH, DEFAULT_HEIGHT};
    std::size_t threadCount_{DEFAULT_THREAD_COUNT_FALLBACK};
    std::string imageFileName_;
};

#endif /* FRACTALARGS_HPP_ */