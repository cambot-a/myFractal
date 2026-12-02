/*
** EPITECH PROJECT, 2026
** ExceptionHandler.hpp
** File description:
** declaration of StdEpitech::ExceptionHandler, runs risky code and turns its
** exceptions into EPI_FUNC_FAILURE
*/

#ifndef STDEPITECH_EXCEPTIONHANDLER_HPP_
    #define STDEPITECH_EXCEPTIONHANDLER_HPP_
    #include <functional>

namespace StdEpitech {

/**
 * @class ExceptionHandler
 *
 * @brief runs a block of code and reports its exceptions
 *
 * HelpException: message and help on stderr. FatalException: message on
 * stderr. Any other std::exception: "Unexpected exception" and the message.
 */
class ExceptionHandler {
public:
    /**
     * @brief runs riskyCode, catching and reporting what it throws
     *
     * @returns EPI_FUNC_SUCCESS if riskyCode returned normally,
     * EPI_FUNC_FAILURE if it threw
     */
    static int handle(const std::function<int()> &riskyCode);
};

} // namespace StdEpitech

/**
 * \def STDEPITECH_EXCEPTION_HANDLER
 *
 * @brief runs its arguments as a block inside StdEpitech::ExceptionHandler
 *
 * The block is the body of a lambda capturing by reference: `return;` leaves
 * the block, not the enclosing function. Variadic so that commas in the block
 * do not split it into several macro arguments.
 */
// NOLINTBEGIN(cppcoreguidelines-macro-usage)
    #define STDEPITECH_EXCEPTION_HANDLER(...)                                  \
        StdEpitech::ExceptionHandler::handle([&]() { __VA_ARGS__ })
// NOLINTEND(cppcoreguidelines-macro-usage)

#endif /* STDEPITECH_EXCEPTIONHANDLER_HPP_ */
