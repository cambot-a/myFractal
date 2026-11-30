/*
** EPITECH PROJECT, 2026
** FractalFlags.hpp
** File description:
** FractalFlags
*/

#ifndef FRACTALFLAGS_HPP_
    #define FRACTALFLAGS_HPP_
    #include <string>
    #include <string_view>
    #include <unordered_map>

using FractalFlags = std::unordered_map<std::string, std::string>;

inline constexpr std::string_view IMAGE_FLAG = "-i";

#endif /* FRACTALFLAGS_HPP_ */
