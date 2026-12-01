/*
** EPITECH PROJECT, 2026
** ProgramArgs.cpp
** File description:
** ProgramArgs
*/

#include "StdEpitech/ProgramArgs.hpp"

#include "Exceptions/ProgramArgsException.hpp"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <ostream>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

ProgramArgs::ProgramArgs(int argc, char **argv)
{
    const std::span<char *> argvSpan(argv, static_cast<std::size_t>(argc));

    this->assign(argvSpan.begin(), argvSpan.end());
    this->detectHelpFlag();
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

    this->clear();
    for (const std::string_view arg : argvOld) {
        std::size_t start = arg.find_first_not_of(separatorList);
        while (start != std::string_view::npos) {
            const std::size_t end = arg.find_first_of(separatorList, start);
            this->emplace_back(arg.substr(start, end - start));
            start = arg.find_first_not_of(separatorList, end);
        }
    }
}

bool ProgramArgs::isHelpRequested() const
{
    return helpRequested_;
}

void ProgramArgs::printHelp(std::ostream &stream)
{
    const std::ifstream helpFile{std::string(HELP_FILE_PATH)};

    if (!helpFile.is_open()) {
        throw ProgramArgsException("ProgramArgsException: cannot open "
            + std::string(HELP_FILE_PATH));
    }
    stream << helpFile.rdbuf();
}

void ProgramArgs::detectHelpFlag()
{
    helpRequested_ = std::ranges::any_of(*this, [](const std::string &arg) {
        return arg == HELP_SHORT_FLAG || arg == HELP_LONG_FLAG;
    });
}
