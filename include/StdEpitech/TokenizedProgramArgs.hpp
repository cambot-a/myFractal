/*
** EPITECH PROJECT, 2026
** TokenizedProgramArgs.hpp
** File description:
** TokenizedProgramArgs
*/

#ifndef TOKENIZEDPROGRAMARGS_HPP_
    #define TOKENIZEDPROGRAMARGS_HPP_
    #include "StdEpitech/ProgramArgs.hpp"
    #include "StdEpitech/FlagTokenizer.hpp"

    #include <unordered_map>
    #include <vector>
    #include <string>
    #include <utility>

using FlagTokenizerList = std::vector<FlagTokenizer>;
using ArgTokens = std::unordered_map<std::string, std::vector<std::string>>;

class TokenizedProgramArgs
{
public:
    TokenizedProgramArgs(int argc, char **argv,
        const std::string &separatorList,
        const FlagTokenizerList &tokenizer={});
    TokenizedProgramArgs(const ProgramArgs &args,
        const std::string &separatorList,
        const FlagTokenizerList &tokenizer={});
    TokenizedProgramArgs(int argc, char **argv,
        const FlagTokenizerList &tokenizer={});
    explicit TokenizedProgramArgs(const ProgramArgs &args,
        const FlagTokenizerList &tokenizer={});
    [[nodiscard]] const ArgTokens &getArgTokens() const;
    [[nodiscard]] const ProgramArgs &getProgramArguments() const;
private:
    ArgTokens argTokens_;
    ProgramArgs programArguments_;
};

#endif /* TOKENIZEDPROGRAMARGS_HPP_ */
