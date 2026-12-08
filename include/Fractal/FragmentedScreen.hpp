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
    // sf::Vector2's constructor only stores two numbers and cannot throw
    // NOLINTBEGIN(cert-err58-cpp)
    // static inline const sf::Vector2<std::size_t> MAX_FRAGMENT_SIZE{
        // 384U, 216U};
    // NOLINTEND(cert-err58-cpp)
    // static ScreenPortion getQuad(const ScreenPortion &portion,
        // const sf::Vector2<std::size_t> &targetPortionSize,
        // const QuadSelect quadSelect);
    // static std::list<ScreenPortion> fragmentScreen(
        // const ScreenPortion &screen);
    static inline const std::size_t MAX_FRAGMENT_SIZE = 82944U;
    std::vector<ScreenPtionFragment> fragmentScreen(const ScreenPortion &screen);
    Render defragment();
    std::vector<ScreenPtionFragment> screenFragments_{};
    sf::Vector2<std::size_t> finalRenderSize_;
    ScreenPortion screen_;
    bool dirty_{true};
};

#endif /* FRAGMENTEDSCREEN_HPP_ */