/*
** EPITECH PROJECT, 2026
** FractalRendererFactory.hpp
** File description:
** FractalRendererFactory
*/

#ifndef FRACTALRENDERERFACTORY_HPP_
    #define FRACTALRENDERERFACTORY_HPP_
    #include "StdEpitech/ProgramArgs.hpp"
    #include "Fractal/Renderer/AFractalRenderer.hpp"
    #include "StdEpitech/TokenizedProgramArgs.hpp"
    #include <memory>

class FractalRendererFactory {
public:
    static std::unique_ptr<AFractalRenderer> createRenderer(
        const ProgramArgs &programArgs);
private:
    static FlagTokenizerList createFlagTokenizers();
};

#endif /* FRACTALRENDERERFACTORY_HPP_ */