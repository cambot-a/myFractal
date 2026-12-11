/*
** EPITECH PROJECT, 2026
** ScreenPtionFragment.hpp
** File description:
** ScreenPtionFragment
*/

#ifndef SCREENPTIONFRAGMENT_HPP_
    #define SCREENPTIONFRAGMENT_HPP_
    #include "Fractal/ScreenPortion.hpp"
    #include <SFML/System/Vector2.hpp>
    #include <cstddef>
    #include <cstdint>
    #include <vector>

class ScreenPtionFragment
{
public:
    ScreenPtionFragment(const ScreenPortion &screen, std::size_t index,
        std::size_t fragmentSize);
    void renderFragment();
    std::vector<std::uint8_t> extractRenderedMemory();
private:
    class ScreenPtionIt
    {
    public:
        explicit ScreenPtionIt(const ScreenPtionFragment &screenPtion);
        ScreenPtionIt &operator++();
        [[nodiscard]] bool isPortionEnd() const;
        [[nodiscard]] sf::Vector2<double> getPixelCoords() const;
    private:
        std::size_t itLineSize_;
        std::size_t itLineIndex_;
        std::size_t itLineRow_;
        double itPixelSize_;
        sf::Vector2<double> itOrigin_;
        std::size_t itIndex_{0};
        std::size_t itSize_;
    };
    std::size_t fragmentSize_;
    std::size_t lineSize_;
    std::size_t lineIndex_;
    std::size_t lineRow_;
    double pixelSize_;
    sf::Vector2<double> startCoord_;
    std::vector<std::uint8_t> renderedMemory_;
    std::size_t iterCount_;
};

#endif /* SCREENPTIONFRAGMENT_HPP_ */
