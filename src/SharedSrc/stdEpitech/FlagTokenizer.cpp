/*
** EPITECH PROJECT, 2026
** FlagTokenizer.cpp
** File description:
** FlagTokenizer
*/

#include "StdEpitech/FlagTokenizer.hpp"

#include "StdEpitech/Exceptions/CommandLineException.hpp"
#include "StdEpitech/Exceptions/FatalException.hpp"

#include <regex>
#include <string>
#include <utility>
#include <vector>

FlagTokenizer::FlagTokenizer(const std::string &regexString,
                             const std::vector<std::string> &argRegexes)
    : regexString_(regexString), flagRegex_(compileRegex(regexString))
{
    for (const auto &argRgx : argRegexes) {
        this->argRegexes_.push_back(compileRegex(argRgx));
    }
}

std::regex FlagTokenizer::compileRegex(const std::string &pattern)
{
    try {
        return std::regex(pattern);
    } catch (const std::regex_error &e) {
        throw StdEpitech::FatalException(e.what());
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
            throw CommandLineException("too few values after a flag");
        }
        if (!(std::regex_match(*item, argRgx))) {
            throw CommandLineException("invalid flag value '" + *item + "'");
        }
        flagValues.push_back(*item);
    }
    return {regexString_, flagValues};
}
