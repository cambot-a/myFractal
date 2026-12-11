/*
** EPITECH PROJECT, 2026
** FragmentedScreen.hpp
** File description:
** FragmentedScreen
*/

#ifndef FRAGMENTEDSCREEN_HPP_
    #define FRAGMENTEDSCREEN_HPP_
    #include "Fractal/Renderer/Render.hpp"
    #include "Fractal/ScreenPortion.hpp"
    #include "Fractal/ThreadPool.hpp"
    #include "Fractal/ScreenPtionFragment.hpp"

    #include <SFML/System/Vector2.hpp>
    #include <cstddef>
    #include <cstdint>
    #include <memory>
    #include <vector>

class FragmentedScreen
{
public:
    explicit FragmentedScreen(ScreenPortion &&screen);
    [[nodiscard]] Render render(std::unique_ptr<ThreadPool> &threadPool);
    [[nodiscard]] sf::Vector2<std::size_t> getPpmResolution() const;
    void applyZoom(double factor);
    void incrementIter(int increment);
    [[nodiscard]] sf::Vector2<double> getPortionSize() const;
    void applyMove(sf::Vector2<double> moveVector);
private:
    void reFragmentIfDirty();
    enum class QuadSelect : std::uint8_t {
        QUAD1,
        QUAD2
    };
    /**
     * \def MAX_FRAGMENT_SIZE
     *
     * @brief the maximum pixels allocated per thread task
     *
     * This constant is used to divide the tasks given to the threads,
     *
     * @note If set to 0, throws a FractalException upon first use
     *
     */
    static inline const std::size_t MAX_FRAGMENT_SIZE = 82944U;
    static std::vector<ScreenPtionFragment> fragmentScreen(
        const ScreenPortion &screen);
    Render defragment();
    std::vector<ScreenPtionFragment> screenFragments_;
    sf::Vector2<std::size_t> finalRenderSize_;
    ScreenPortion screen_;
    bool dirty_{true};
};

#endif /* FRAGMENTEDSCREEN_HPP_ */