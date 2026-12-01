/*
** EPITECH PROJECT, 2026
** FractalArgTokens.hpp
** File description:
** FractalArgTokens
*/

#ifndef FRACTALARGTOKENS_HPP_
    #define FRACTALARGTOKENS_HPP_
    #include <string_view>


inline constexpr std::string_view SIZE_T_REGEX = "^(\\d{1,20})$";
inline constexpr std::string_view STRING_REGEX = "^.*$";
inline constexpr std::string_view DOUBLE_REGEX =
    R"re(^[+-]?((0|[1-9]\d*)(\.\d*)?|\.\d+)([eE][+-]?([1-9]\d*))?$)re";
inline constexpr std::string_view CENTER_FLAG_REGEX = "^(-c|--center)$";
inline constexpr std::string_view DESTSIZE_FLAG_REGEX = "^(-d|--destsize)$";
inline constexpr std::string_view ZOOM_FLAG_REGEX = "^(-z|--zoom)$";
inline constexpr std::string_view THREADS_FLAG_REGEX = "^(-t|--threads)$";
inline constexpr std::string_view IMAGE_FLAG_REGEX = "^(-i|--image)$";


#endif /* FRACTALARGTOKENS_HPP_ */