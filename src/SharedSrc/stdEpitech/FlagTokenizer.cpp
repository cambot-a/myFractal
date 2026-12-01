/*
** EPITECH PROJECT, 2026
** FlagTokenizer.cpp
** File description:
** FlagTokenizer
*/

#include "StdEpitech/FlagTokenizer.hpp"

#include "Exceptions/FlagTokenizerException.hpp"

#include <regex>
#include <string>
#include <utility>
#include <vector>

FlagTokenizer::FlagTokenizer(std::string regexString,
                             const std::vector<std::string> &argRegexes)
    : regexString_(regexString),
      flagRegex_(regexString.data(), regexString.length())
{
    for (auto argRgx : argRegexes) {
        this->argRegexes_.emplace_back(argRgx.data(), argRgx.length());
    }
}

bool FlagTokenizer::isInstance(const std::string &arg) const
{
    return std::regex_match(arg, flagRegex_);
}

std::pair<std::string, std::vector<std::string>> FlagTokenizer::tokenize(
    std::vector<std::string>::const_iterator &item,
    std::vector<std::string>::const_iterator end) const
{
    std::vector<std::string> flagValues = {};

    for (const auto &argRgx : argRegexes_) {
        ++item;
        if (item == end) {
            throw FlagTokenizerException(
                "FlagTokenizerException : too few arguments in flag arguments");
        }
        if (!(std::regex_match(*item, argRgx))) {
            throw FlagTokenizerException(
                "FlagTokenizerException : parsing failed in flag arguments");
        }
        flagValues.push_back(*item);
    }
    return {regexString_, flagValues};
}
