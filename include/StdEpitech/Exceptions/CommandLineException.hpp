/*
** EPITECH PROJECT, 2026
** CommandLineException.hpp
** File description:
** declaration of CommandLineException, any mistake in the command line
*/

#ifndef COMMANDLINEEXCEPTION_HPP_
    #define COMMANDLINEEXCEPTION_HPP_
    #include "StdEpitech/Exceptions/HelpException.hpp"

class CommandLineException : public StdEpitech::HelpException {
public:
    using StdEpitech::HelpException::HelpException;
};

#endif /* COMMANDLINEEXCEPTION_HPP_ */
