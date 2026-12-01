/*
** EPITECH PROJECT, 2026
** TokenizedProgramArgs.cpp
** File description:
** TokenizedProgramArgs
*/

#include "StdEpitech/TokenizedProgramArgs.hpp"

#include "Exceptions/FractalArgException.hpp"
#include "StdEpitech/FlagTokenizer.hpp"

#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

TokenizedProgramArgs::TokenizedProgramArgs(int argc, char **argv,
                                           const std::string &separatorList,
                                           const FlagTokenizerList &tokenizer)
    : TokenizedProgramArgs(ProgramArgs(argc, argv), separatorList, tokenizer)
{}

TokenizedProgramArgs::TokenizedProgramArgs(int argc, char **argv,
                                           const FlagTokenizerList &tokenizer)
    : TokenizedProgramArgs(ProgramArgs(argc, argv), "", tokenizer)
{}

TokenizedProgramArgs::TokenizedProgramArgs(
    const ProgramArgs &args, const std::string &separatorList,
    const FlagTokenizerList &tokenizerList)
{
    std::string arg;
    ProgramArgs splitArgs = args;

    splitArgs.resplit(separatorList);
    for (auto argIter = splitArgs.cbegin(); argIter != splitArgs.cend();
         ++argIter) {
        arg = *argIter;
        const auto flagArgumentIter = std::ranges::find_if(
            tokenizerList, [arg](const FlagTokenizer &tokenizer) {
                return tokenizer.isInstance(arg);
            });
        if (flagArgumentIter == tokenizerList.end()) {
            this->programArguments_.push_back(arg);
        } else {
            auto flagArgs =
                flagArgumentIter->tokenize(argIter, splitArgs.end());
            if (this->argTokens_.contains(flagArgs.first)) {
                throw FractalArgException("FractalArgException: duplicate arg");
            }
            this->argTokens_.insert({flagArgs.first, flagArgs.second});
        }
    }
}

TokenizedProgramArgs::TokenizedProgramArgs(
    const ProgramArgs &args, const FlagTokenizerList &tokenizerList)
    : TokenizedProgramArgs(args, "", tokenizerList)
{}

const ArgTokens &TokenizedProgramArgs::getArgTokens() const
{
    return argTokens_;
}

const ProgramArgs &TokenizedProgramArgs::getProgramArguments() const
{
    return programArguments_;
}
