/*
** EPITECH PROJECT, 2026
** FractalFlags.hpp
** File description:
** FractalFlags
*/

#ifndef FRACTALFLAGS_HPP_
    #define FRACTALFLAGS_HPP_
    #include <cstdint>

using FractalFlags = std::int8_t;

inline constexpr FractalFlags IMAGE_FLAG = 0x01;
inline constexpr FractalFlags CSFML_FLAG = 0x02;

inline constexpr FractalFlags DEFAULT_FRACTAL_FLAGS = CSFML_FLAG;

#endif /* FRACTALFLAGS_HPP_ */
