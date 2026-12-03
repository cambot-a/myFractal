/*
** EPITECH PROJECT, 2026
** Render.hpp
** File description:
** Render
*/

#ifndef FRACTALRENDER_HPP_
    #define FRACTALRENDER_HPP_
    #include <vector>
    #include <cstddef>
    #include <cstdint>
    #include <string>
    #include <string_view>
    #include <SFML/System/Vector2.hpp>

inline constexpr unsigned int PPM_COLOR_DEPTH = 255;
inline constexpr std::string_view PPM_FORMAT = "P3";

class Render
{
public:
    Render(std::vector<uint8_t> imageBytes, sf::Vector2<std::size_t> imageSize);
    [[nodiscard]] const std::vector<uint8_t> &getBytes() const;
    void generatePPM();
    void generatePPM(const std::string &filename);
private:
    static constexpr std::string_view DEFAULT_FILENAME = "out";
    std::vector<std::uint8_t> imageBytes_;
    sf::Vector2<std::size_t> imageSize_;
};

#endif /* FRACTALRENDER_HPP_ */