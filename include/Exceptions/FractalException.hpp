/*
** EPITECH PROJECT, 2026
** FractalException.hpp
** File description:
** FractalException
*/

#ifndef FRACTALEXCEPTION_HPP_
    #define FRACTALEXCEPTION_HPP_
    #include <stdexcept>

class FractalException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

#endif /* FRACTALEXCEPTION_HPP_ */
