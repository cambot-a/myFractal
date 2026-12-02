/*
** EPITECH PROJECT, 2026
** HelpException.hpp
** File description:
** declaration of StdEpitech::HelpException, a fatal error after which the
** help is printed
*/

#ifndef STDEPITECH_HELPEXCEPTION_HPP_
    #define STDEPITECH_HELPEXCEPTION_HPP_
    #include "StdEpitech/Exceptions/FatalException.hpp"

namespace StdEpitech {

class HelpException : public FatalException {
public:
    using FatalException::FatalException;
};

} // namespace StdEpitech

#endif /* STDEPITECH_HELPEXCEPTION_HPP_ */
