/*
** EPITECH PROJECT, 2026
** NumberParser.cpp
** File description:
** implementation of NumberParser
*/

#include "StdEpitech/NumberParser.hpp"

#include "StdEpitech/Exceptions/CommandLineException.hpp"

#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>

std::size_t NumberParser::strToSizeCapped(const std::string &sizeString,
                                          std::size_t cap, int base)
{
    try {
        const unsigned long long int longPlayerCap =
            std::stoull(sizeString, nullptr, base);
        if (longPlayerCap > cap) {
            throw CommandLineException("flag token out of range");
        }
        auto playerCap = static_cast<std::size_t>(longPlayerCap);
        return playerCap;
    } catch (std::exception &e) {
        std::cerr << e.what() << '\n';
        throw CommandLineException("flag token must be a positive int");
    }
}

double NumberParser::strToDouble(const std::string &doubleString)
{
    std::size_t parsedLength = 0;
    double value = 0.0;

    try {
        value = std::stod(doubleString, &parsedLength);
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        throw CommandLineException("flag token must be a decimal number");
    }
    if (parsedLength != doubleString.size() || !std::isfinite(value)) {
        throw CommandLineException("flag token must be a finite number");
    }
    return value;
}
