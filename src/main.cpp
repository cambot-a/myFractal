/*
** EPITECH PROJECT, 2026
** main.cpp
** File description:
** entry point of myFractal
*/

#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/FractalRendererFactory.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/Exceptions/FatalException.hpp"
#include "StdEpitech/Exceptions/HelpException.hpp"
#include "StdEpitech/ProgramArgs.hpp"

#include <exception>
#include <iostream>
#include <memory>

int main(int argc, char **argv)
{
    try {
        const ProgramArgs programArgs(argc, argv);
        if (programArgs.isHelpRequested()) {
            ProgramArgs::printHelp(std::cout);
            return EPI_EXIT_SUCCESS;
        }
        const std::unique_ptr<AFractalRenderer> fractalRenderer =
            FractalRendererFactory::createRenderer(programArgs);
        fractalRenderer->runRenderer();
    } catch (const StdEpitech::HelpException &e) {
        std::cerr << e.what() << '\n';
        ProgramArgs::printHelp(std::cerr);
        return EPI_EXIT_FAILURE;
    } catch (const StdEpitech::FatalException &e) {
        std::cerr << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    } catch (const std::exception &e) {
        std::cerr << "Unexpected exception : " << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    }
    return EPI_EXIT_SUCCESS;
}
