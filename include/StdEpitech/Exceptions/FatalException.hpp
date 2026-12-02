/*
** EPITECH PROJECT, 2026
** FatalException.hpp
** File description:
** declaration of StdEpitech::FatalException, parent of every error that
** ends the program with code 84
*/

#ifndef STDEPITECH_FATALEXCEPTION_HPP_
    #define STDEPITECH_FATALEXCEPTION_HPP_
    #include <stdexcept>

namespace StdEpitech {

class FatalException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

} // namespace StdEpitech

#endif /* STDEPITECH_FATALEXCEPTION_HPP_ */
