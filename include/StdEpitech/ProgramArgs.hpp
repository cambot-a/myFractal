/*
** EPITECH PROJECT, 2026
** ProgramArgs.hpp
** File description:
** declaration of ProgramArgs, encapsulation for char **argv
*/

#ifndef PROGRAMARGS_
    #define PROGRAMARGS_
    #include <vector>
    #include <string>

class ProgramArgs : public std::vector<std::string> {
public:
    ProgramArgs() = default;
    ProgramArgs(int arg, char **argv);
};

#endif /* PROGRAMARGS_ */
