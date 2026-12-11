/*
** EPITECH PROJECT, 2026
** AFractalRenderer.hpp
** File description:
** AFractalRenderer
*/

#ifndef AFRACTALRENDERER_HPP_
    #define AFRACTALRENDERER_HPP_
    #include "Fractal/FragmentedScreen.hpp"
    #include "Fractal/Renderer/Render.hpp"
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"
    #include <cstddef>
    #include <memory>

class AFractalRenderer {
public:
    AFractalRenderer(ScreenPortion screenPortion,
                     std::size_t workerCount);
    AFractalRenderer(const AFractalRenderer &renderer) = delete;
    AFractalRenderer &operator=(
        const AFractalRenderer &renderer) = delete;
    AFractalRenderer(AFractalRenderer &&renderer) = delete;
    AFractalRenderer &operator=(AFractalRenderer &&renderer) = delete;
    virtual void runRenderer() = 0;
    virtual ~AFractalRenderer() = default;
protected:
    [[nodiscard]] Render render();
    [[nodiscard]] FragmentedScreen &getFragmentedScreenPortion();
    [[nodiscard]] std::unique_ptr<ThreadPool> &getThreadPool();
private:
    FragmentedScreen fragmentedScreenPortion_;
    std::unique_ptr<ThreadPool> threadPool_;
};

#endif /* AFRACTALRENDERER_HPP_ */
