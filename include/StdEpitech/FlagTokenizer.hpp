/*
** EPITECH PROJECT, 2026
** FlagTokenizer.hpp
** File description:
** FlagTokenizer
*/

#ifndef FLAGTOKENIZER_HPP_
    #define FLAGTOKENIZER_HPP_
    #include <vector>
    #include <string>
    #include <utility>
    #include <regex>

class FlagTokenizer
{
public:
    FlagTokenizer(const std::string &regexString,
        const std::vector<std::string> &argRegexes);
    [[nodiscard]] bool isInstance(const std::string &arg) const;
    std::pair<std::string, std::vector<std::string>> tokenize(
        std::vector<std::string>::const_iterator &item,
        std::vector<std::string>::const_iterator end) const;
private:
    static std::regex compileRegex(const std::string &pattern);
    std::string regexString_;
    std::regex flagRegex_;
    std::vector<std::regex> argRegexes_;
};

#endif /* FLAGTOKENIZER_HPP_ */