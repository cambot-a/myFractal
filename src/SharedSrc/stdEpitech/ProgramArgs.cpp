/*
** EPITECH PROJECT, 2026
** ProgramArgs.cpp
** File description:
** ProgramArgs
*/

#include "StdEpitech/ProgramArgs.hpp"

#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

ProgramArgs::ProgramArgs(int argc, char **argv)
{
    const std::span<char *> argvSpan(argv, static_cast<std::size_t>(argc));

    this->assign(argvSpan.begin(), argvSpan.end());
}

ProgramArgs::ProgramArgs(int argc, char **argv,
                         const std::string &separatorList)
    : ProgramArgs(argc, argv)
{
    this->resplit(separatorList);
}

void ProgramArgs::resplit(const std::string &separatorList)
{
    const std::vector<std::string> argvOld = std::move(*this);

    *this = {};
    for (const std::string_view arg : argvOld) {
        std::size_t start = arg.find_first_not_of(separatorList);
        while (start != std::string_view::npos) {
            const std::size_t end = arg.find_first_of(separatorList, start);
            this->emplace_back(arg.substr(start, end - start));
            start = arg.find_first_not_of(separatorList, end);
        }
    }
}
