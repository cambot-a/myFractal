/*
** EPITECH PROJECT, 2026
** ProgramArgs.cpp
** File description:
** ProgramArgs
*/

#include "StdEpitech/ProgramArgs.hpp"

#include <cstddef>
#include <span>

ProgramArgs::ProgramArgs(int argc, char **argv)
{
    const std::span<char *> argvSpan(argv, static_cast<std::size_t>(argc));
    this->assign(argvSpan.begin(), argvSpan.end());
}
