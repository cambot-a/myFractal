/*
** EPITECH PROJECT, 2026
** ScreenShotRenderer.hpp
** File description:
** ScreenShotRenderer
*/

#ifndef SCREENSHOTRENDERER_HPP_
    #define SCREENSHOTRENDERER_HPP_
    #include "Fractal/Renderer/AFractalRenderer.hpp"
    #include "Fractal/FractalFlags.hpp"
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"

class ScreenShotRenderer final : public AFractalRenderer {
public:
    ScreenShotRenderer(FractalFlags flags,
                     ScreenPortion screenPortion,
                     std::size_t workerCount,
                     std::string fileName
                    );
    ScreenShotRenderer(const ScreenShotRenderer &renderer) = delete;
    ScreenShotRenderer &operator=(
        const ScreenShotRenderer &renderer) = delete;
    ScreenShotRenderer(ScreenShotRenderer &&renderer) = delete;
    ScreenShotRenderer &operator=(ScreenShotRenderer &&renderer) = delete;
    ~ScreenShotRenderer() override;
    void runRenderer() override;
private:
        std::string fileName_;
};

#endif /* SCREENSHOTRENDERER_HPP_ */
