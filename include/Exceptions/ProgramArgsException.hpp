/*
** EPITECH PROJECT, 2026
** ProgramArgsException.hpp
** File description:
** declaration of ProgramArgsException, errors of the ProgramArgs wrapper
*/

#ifndef PROGRAMARGSEXCEPTION_HPP_
    #define PROGRAMARGSEXCEPTION_HPP_
    #include <stdexcept>

class ProgramArgsException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

#endif /* PROGRAMARGSEXCEPTION_HPP_ */
