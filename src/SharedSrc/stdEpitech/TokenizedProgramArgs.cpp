/*
** EPITECH PROJECT, 2026
** TokenizedProgramArgs.cpp
** File description:
** TokenizedProgramArgs
*/

#include "StdEpitech/TokenizedProgramArgs.hpp"

#include "Exceptions/FractalArgException.hpp"

#include <unordered_map>
#include <algorithm>

TokenizedProgramArgs::TokenizedProgramArgs(int argc, char **argv,
    const std::string separatorList, const FlagTokenizerList &tokenizer)
    : TokenizedProgramArgs(ProgramArgs(argc, argv), separatorList, tokenizer)
{}

TokenizedProgramArgs::TokenizedProgramArgs(int argc, char **argv,
    const FlagTokenizerList &tokenizer)
    : TokenizedProgramArgs(ProgramArgs(argc, argv), "", tokenizer)
{}

TokenizedProgramArgs::TokenizedProgramArgs(ProgramArgs args,
    const std::string separatorList, const FlagTokenizerList &tokenizerList)
{
    std::string arg;
    ProgramArgs splitArgs = args;

    splitArgs.resplit(separatorList);
    for (std::vector<std::string>::const_iterator argIter =
        splitArgs.begin(); argIter != splitArgs.end();
            ++argIter) {
        arg = *argIter;
        FlagTokenizerList::const_iterator flagArgumentIter = find_if(
            tokenizerList.begin(), tokenizerList.end(),
                [arg](const FlagTokenizer &tokenizer) {
                    return tokenizer.isInstance(arg);
                }
            );
        if (flagArgumentIter == tokenizerList.end()) {
            this->programArguments_.push_back(arg);
        } else {
            auto flagArgs = flagArgumentIter->tokenize(argIter,
                splitArgs.end());
            if (this->argTokens_.contains(flagArgs.first)) {
                throw FractalArgException("FractalArgException: duplicate arg");
            }
            this->argTokens_.insert({flagArgs.first, flagArgs.second});
        }
    }
}

TokenizedProgramArgs::TokenizedProgramArgs(ProgramArgs args,
    const FlagTokenizerList &tokenizerList)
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
