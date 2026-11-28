/*
** EPITECH PROJECT, 2026
** FractalFlags.hpp
** File description:
** FractalFlags
*/

#ifndef FRACTALFLAGS_HPP_
    #define FRACTALFLAGS_HPP_
    #define IMAGE_FLAG 0x01
    #define CSFML_FLAG 0X02

using FractalFlags = char;

inline constexpr FractalFlags DEFAULT_FRACTAL_FLAGS = CSFML_FLAG;

#endif /* FRACTALFLAGS_HPP_ */
