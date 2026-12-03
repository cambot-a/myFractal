/*
** EPITECH PROJECT, 2026
** main.cpp
** File description:
** entry point of myFractal
*/

#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/FractalRendererFactory.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/ExceptionHandler.hpp"
#include "StdEpitech/ProgramArgs.hpp"

#include <iostream>
#include <memory>

// clang-format off
int main(int argc, char **argv)
{
    const int codeFailureCheck = STDEPITECH_EXCEPTION_HANDLER(
        const ProgramArgs programArgs(argc, argv);
        if (programArgs.isHelpRequested()) {
            ProgramArgs::printHelp(std::cout);
        } else {
            const std::unique_ptr<AFractalRenderer> fractalRenderer =
                FractalRendererFactory::createRenderer(programArgs);
            fractalRenderer->runRenderer();
        }
        return EPI_FUNC_SUCCESS;
    );
    if (codeFailureCheck == EPI_FUNC_FAILURE) {
        return EPI_EXIT_FAILURE;
    }
    return EPI_EXIT_SUCCESS;
}
// clang-format on
