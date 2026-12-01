/*
** EPITECH PROJECT, 2026
** NumberParser.hpp
** File description:
** declaration of NumberParser, checked conversions from strings to numbers
*/

#ifndef NUMBERPARSER_HPP_
    #define NUMBERPARSER_HPP_
    #include "StdEpitech.hpp"

    #include <climits>
    #include <cstddef>
    #include <string>

class NumberParser {
public:
    static std::size_t strToSizeCapped(const std::string &sizeString,
        std::size_t cap=ULONG_MAX, int base=PROGRAM_BASE);
    [[nodiscard]] static double strToDouble(const std::string &doubleString);
};

#endif /* NUMBERPARSER_HPP_ */
