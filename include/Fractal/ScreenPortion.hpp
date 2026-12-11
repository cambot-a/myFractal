/*
** EPITECH PROJECT, 2026
** ScreenPortion.hpp
** File description:
** ScreenPortion
*/

#ifndef SCREENPORTION_HPP_
    #define SCREENPORTION_HPP_
    #include "Fractal/Renderer/Render.hpp"
    #include "FractalArgs.hpp"

    #include <SFML/System/Vector2.hpp>
    #include <SFML/System/Vector3.hpp>
    #include <cstddef>
    #include <cstdint>
    #include <ostream>
    #include <vector>

class ScreenPortion {
public:
    explicit ScreenPortion(const sf::Vector2<std::size_t> & ppmResolution);
    explicit ScreenPortion(const FractalArgs &flags);
    ScreenPortion(const ScreenPortion &portionToTranslate,
        sf::Vector2<double> bottomLeft,
        sf::Vector2<std::size_t> ppmResolution);
    ScreenPortion(const ScreenPortion &other, int buffSize);
    ScreenPortion(const ScreenPortion &other);
    ScreenPortion &operator=(const ScreenPortion &other);
    ScreenPortion(ScreenPortion &&other) noexcept = default;
    ScreenPortion &operator=(ScreenPortion &&other) noexcept = default;
    ~ScreenPortion() = default;
    void throwIfCorrupted() const;
    void runRenderer();
    [[nodiscard]] double getPixelSize() const;
    [[nodiscard]] sf::Vector2<double> getBottomLeft() const;
    [[nodiscard]] sf::Vector2<double> getPortionSize() const;
    [[nodiscard]] sf::Vector2<std::size_t> getPpmResolution() const;
    [[nodiscard]] std::size_t getIterCount() const;
    [[nodiscard]] Render getRender() const;
    [[nodiscard]] Render render();
    void applyZoom(double zoom);
    void applyMove(sf::Vector2<double> move);
    friend std::ostream &operator<<(std::ostream &stream,
        const ScreenPortion &screenPortion);
    void incrementIter(int increment);
    /**
     * @class MandleBrotShader
     *
     * @brief the Mandelbrot computations of a ScreenPortion, as static
     * functions only
     */
    class MandleBrotShader {
    public:
        static inline const std::uint8_t COLOR_DEPTH = 255;
        static inline const std::size_t MIN_MANDLEBROT_ITER = 10;
        static inline const std::size_t START_MANDLEBROT_ITER = 10;
        static inline const double MAX_MANDLEBROT_DERIV = 2.0F;
        [[nodiscard]] static std::vector<std::uint8_t> renderPixel(
            const ScreenPortion &portion, std::size_t imageX,
            std::size_t imageY);
        [[nodiscard]] static std::vector<std::uint8_t> renderPixel(
            sf::Vector2<double> coord,
            std::size_t iterCount = START_MANDLEBROT_ITER);
        static void addPixelToBuffer(std::vector<std::uint8_t> &buffer,
            sf::Vector3<std::uint8_t> pixel);
        static std::vector<std::uint8_t> pixelShader(double real,
                                                     double imaginary,
                                                     double intensity);
    };
private:
    sf::Vector2<double> bottomLeft_;
    sf::Vector2<std::size_t> ppmResolution_;
    double pixelSize_{0.0};
    sf::Vector2<double> center_{0, 0};
    std::vector<std::uint8_t> renderBuffer_;
    std::size_t iterCount_{MandleBrotShader::START_MANDLEBROT_ITER};
};

#endif /* SCREENPORTION_HPP_ */
