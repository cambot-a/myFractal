/*
** EPITECH PROJECT, 2026
** main.cpp
** File description:
** entry point of myFractal
*/

#include "Exceptions/FractalException.hpp"
#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Fractal/Renderer/FractalRendererFactory.hpp"
#include "StdEpitech.hpp"
#include "StdEpitech/ProgramArgs.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

int main(int argc, char **argv)
{
    try {
        std::unique_ptr<AFractalRenderer> fractalRenderer =
            FractalRendererFactory::createRenderer(ProgramArgs(argc, argv));
        fractalRenderer->runRenderer();
    } catch (const FractalException &e) {
        std::cerr << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    } catch (const std::runtime_error &e) {
        std::cerr << "Unexpected exception : " << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    }
    return EPI_EXIT_SUCCESS;
}
