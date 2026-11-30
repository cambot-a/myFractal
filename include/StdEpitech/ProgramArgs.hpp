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
    /**
     * @brief arbitrary split constructor for the ProgramArgs class
     *
     * same as ProgramArgs(ac, av), but it calls resplit() on the vector using
     * the separator list, this can be useful if you want flags with commas or
     * '='
     * 
     * @see ProgramArgs::resplit
     */
    ProgramArgs(int argc, char **argv, const std::string &separatorList);
    /**
     * @brief arbitrary separator split method for the ProgramArgs class
     *
     * split the arguments into a new argument list using the provided
     * separators
     * 
     * @see ProgramArgs::resplit
     */
    void resplit(const std::string &separatorList=" ");
};

#endif /* PROGRAMARGS_ */
