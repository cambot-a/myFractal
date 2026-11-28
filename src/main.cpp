/*
** EPITECH PROJECT, 2026
** main.cpp
** File description:
** entry point of myFractal
*/

#include "StdEpitech/ProgramArgs.hpp"
#include "StdEpitech.hpp"
#include "Fractal/Renderer/FractalRendererFactory.hpp"
#include "Fractal/Renderer/AFractalRenderer.hpp"
#include "Exceptions/FractalException.hpp"

int main(int argc, char **argv)
{
    try {
        std::unique_ptr<AFractalRenderer> fractalRenderer
            = FractalRendererFactory::createRenderer(ProgramArgs(argc, argv));
        fractalRenderer->runRenderer();
    } catch(const FractalException& e) {
        std::cerr << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    } catch(const std::exception& e) {
        std::cerr << "Unexpected exception : " << e.what() << '\n';
        return EPI_EXIT_FAILURE;
    }
    return EPI_EXIT_SUCCESS;
}
