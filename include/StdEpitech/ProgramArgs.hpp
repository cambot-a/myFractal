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

/**
 * @class ProgramArgs
 *
 * @brief RAII wrapper for argc/argv
 *
 * inheritance from std::vector that can construct with argc and argv
 */
class ProgramArgs : public std::vector<std::string> {
public:
    ProgramArgs() = default;
    /**
     * @brief constructor for the ProgramArgs class
     *
     * stores the argv into the ProgramArgs class
     * 
     * @see std::vector
     */
    ProgramArgs(int argc, char **argv);
};

#endif /* PROGRAMARGS_ */
