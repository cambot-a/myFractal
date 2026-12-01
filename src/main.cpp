/*
** EPITECH PROJECT, 2026
** main.cpp
** File description:
** entry point of myFractal
*/

#include "Exceptions/FlagTokenizerException.hpp"
#include "Exceptions/FractalArgException.hpp"
#include "Exceptions/FractalException.hpp"
#include "Exceptions/ProgramArgsException.hpp"
#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/FractalRendererFactory.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/ProgramArgs.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

int main(int argc, char **argv)
{
    int exitStatus = EPI_EXIT_SUCCESS;
    bool isUserError = false;

    try {
        const ProgramArgs programArgs(argc, argv);
        if (programArgs.isHelpRequested()) {
            ProgramArgs::printHelp(std::cout);
            return EPI_EXIT_SUCCESS;
        }
        const std::unique_ptr<AFractalRenderer> fractalRenderer =
            FractalRendererFactory::createRenderer(programArgs);
        fractalRenderer->runRenderer();
    } catch (const FractalArgException &e) {
        std::cerr << e.what() << '\n';
        isUserError = true;
        exitStatus = EPI_EXIT_FAILURE;
    } catch (const FlagTokenizerException &e) {
        std::cerr << e.what() << '\n';
        isUserError = true;
        exitStatus = EPI_EXIT_FAILURE;
    } catch (const ProgramArgsException &e) {
        std::cerr << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    } catch (const FractalException &e) {
        std::cerr << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    } catch (const std::runtime_error &e) {
        std::cerr << "Unexpected exception : " << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    }
    if (isUserError) {
        try {
            ProgramArgs::printHelp(std::cerr);
        } catch (const ProgramArgsException &e) {
            std::cerr << e.what() << '\n';
        }
    }
    return exitStatus;
}
