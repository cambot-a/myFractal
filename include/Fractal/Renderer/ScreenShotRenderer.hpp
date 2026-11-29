/*
** EPITECH PROJECT, 2026
** ScreenShotRenderer.hpp
** File description:
** ScreenShotRenderer
*/

#ifndef SCREENSHOTRENDERER_HPP_
    #define SCREENSHOTRENDERER_HPP_
    #include "Fractal/Renderer/AFractalRenderer.hpp"

class ScreenShotRenderer final : public AFractalRenderer {
public:
    using AFractalRenderer::AFractalRenderer;
    ScreenShotRenderer(const ScreenShotRenderer &renderer) = delete;
    ScreenShotRenderer &operator=(
        const ScreenShotRenderer &renderer) = delete;
    ScreenShotRenderer(ScreenShotRenderer &&renderer) = delete;
    ScreenShotRenderer &operator=(ScreenShotRenderer &&renderer) = delete;
    ~ScreenShotRenderer() override;
    void runRenderer() override;
};

#endif /* SCREENSHOTRENDERER_HPP_ */
