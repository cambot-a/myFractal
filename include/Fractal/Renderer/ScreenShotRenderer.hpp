/*
** EPITECH PROJECT, 2026
** ScreenShotRenderer.hpp
** File description:
** ScreenShotRenderer
*/

#ifndef SCREENSHOTRENDERER_HPP_
    #define SCREENSHOTRENDERER_HPP_
    #include "Fractal/Renderer/AFractalRenderer.hpp"
    #include "Fractal/ScreenPortion.hpp"

    #include <cstddef>
    #include <string>
    #include <vector>

class ScreenShotRenderer final : public AFractalRenderer {
public:
    ScreenShotRenderer(ScreenPortion screenPortion,
                     std::size_t workerCount,
                     std::vector<std::string> fileName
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
