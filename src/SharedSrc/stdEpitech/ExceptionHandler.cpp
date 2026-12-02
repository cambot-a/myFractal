/*
** EPITECH PROJECT, 2026
** ExceptionHandler.cpp
** File description:
** implementation of StdEpitech::ExceptionHandler
*/

#include "StdEpitech/ExceptionHandler.hpp"

#include "StdEpitech.hpp"
#include "StdEpitech/Exceptions/FatalException.hpp"
#include "StdEpitech/Exceptions/HelpException.hpp"
#include "StdEpitech/ProgramArgs.hpp"

#include <exception>
#include <functional>
#include <iostream>

int StdEpitech::ExceptionHandler::handle(
    const std::function<int()> &riskyCode)
{
    int returnValue = EPI_FUNC_SUCCESS;
    try {
        returnValue = riskyCode();
    } catch (const StdEpitech::HelpException &e) {
        std::cerr << e.what() << '\n';
        ProgramArgs::printHelp(std::cerr);
        return EPI_FUNC_FAILURE;
    } catch (const StdEpitech::FatalException &e) {
        std::cerr << e.what() << '\n';
        return EPI_FUNC_FAILURE;
    } catch (const std::exception &e) {
        std::cerr << "Unexpected exception : " << e.what() << '\n';
        return EPI_FUNC_FAILURE;
    }
    return returnValue;
}
