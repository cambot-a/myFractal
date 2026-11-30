/*
** EPITECH PROJECT, 2026
** FlagTokenizerException.hpp
** File description:
** FlagTokenizerException
*/

#ifndef FLAGTOKENIZEREXCEPTION_HPP_
    #define FLAGTOKENIZEREXCEPTION_HPP_
    #include <stdexcept>

class FlagTokenizerException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

#endif /* FLAGTOKENIZEREXCEPTION_HPP_ */
