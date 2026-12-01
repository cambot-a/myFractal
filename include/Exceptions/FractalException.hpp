/*
** EPITECH PROJECT, 2026
** FractalException.hpp
** File description:
** FractalException
*/

#ifndef FRACTALEXCEPTION_HPP_
    #define FRACTALEXCEPTION_HPP_
    #include "StdEpitech/Exceptions/FatalException.hpp"

class FractalException : public StdEpitech::FatalException {
public:
    using StdEpitech::FatalException::FatalException;
};

#endif /* FRACTALEXCEPTION_HPP_ */
