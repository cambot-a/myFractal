/*
** EPITECH PROJECT, 2026
** StdEpitech.hpp
** File description:
** shared exit/return codes and the WARN_FEATURE debug macro
*/

#ifndef STDEPITECH_HPP_
    #define STDEPITECH_HPP_
// NOLINTBEGIN(misc-include-cleaner)
    #include <iostream>
    #include <source_location>
    #include "StdEpitech/ProgramArgs.hpp"
// NOLINTEND(misc-include-cleaner)

inline constexpr int EPI_EXIT_FAILURE = 84;
inline constexpr int EPI_EXIT_SUCCESS = 0;
inline constexpr int EPI_FUNC_FAILURE = -1;
inline constexpr int EPI_FUNC_SUCCESS = 0;
inline constexpr int PROGRAM_BASE = 10;

/**
 * \def WARN_FEATURE
 * 
 * @brief warns user that the program used an unfinished feature
 *
 * this macro should be called anywhere some code should be executed but has
 * not been developped yet, usually code defined in a '//TODO'. This issues a
 * warning to cerr so the user knows they are using an undevelopped feature.
 *
 * @note should be removed from all the code when reaching production
 *
 */
    #ifdef DEBUG
// NOLINTBEGIN(performance-avoid-endl)
        #define WARN_FEATURE                                                   \
            std::cerr << std::source_location::current().file_name() << ":"    \
                << std::source_location::current().line() << ":"               \
                << std::source_location::current().column() << ": warning: '"  \
                << std::source_location::current().function_name()             \
                << "'\tis unfinished code" << std::endl
// NOLINTEND(performance-avoid-endl)
    #endif /* DEBUG */
    #ifndef DEBUG
        #define WARN_FEATURE
    #endif /* DEBUG */

#endif /* STDEPITECH_HPP_ */
