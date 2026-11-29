/*
** EPITECH PROJECT, 2026
** ScreenShotRenderer.hpp
** File description:
** ScreenShotRenderer
*/

#ifndef SCREENSHOTRENDERER_HPP_
    #define SCREENSHOTRENDERER_HPP_
    #include "Fractal/Renderer/AFractalRenderer.hpp"

class ScreenShotRenderer : public AFractalRenderer {
public:
    using AFractalRenderer::AFractalRenderer;
    ~ScreenShotRenderer();
    void runRenderer() override;
};

#endif /* SCREENSHOTRENDERER_HPP_ */
