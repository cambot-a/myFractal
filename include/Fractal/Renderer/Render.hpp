/*
** EPITECH PROJECT, 2026
** Render.hpp
** File description:
** Render
*/

#ifndef FRACTALRENDER_HPP_
    #define FRACTALRENDER_HPP_
    #include <vector>
    #include <cstdint>
    #include <string>

class Render
{
private:
    std::vector<std::uint8_t> imageBytes_;
public:
    Render(std::vector<uint8_t> imageBytes);
    void generatePPM(std::string filename);
};

#endif /* FRACTALRENDER_HPP_ */