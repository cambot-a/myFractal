/*
** EPITECH PROJECT, 2026
** ScreenPortionTests.cpp
** File description:
** unit tests of ScreenPortion and its MandleBrotShader
*/

#include "Exceptions/FractalException.hpp"
#include "Fractal/ScreenPortion.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <cstdint>
#include <criterion/criterion.h>
#include <vector>

using Shader = ScreenPortion::MandleBrotShader;

static const double EPSILON = 1e-9;

Test(ScreenPortion, pixel_size_fits_the_set_in_the_smallest_side)
{
    const ScreenPortion screen(sf::Vector2<std::size_t>{400, 200});

    cr_assert_float_eq(screen.getPixelSize(), 4.0 / 200.0, EPSILON);
}

Test(ScreenPortion, default_screen_is_centered_on_origin)
{
    const ScreenPortion screen(sf::Vector2<std::size_t>{400, 200});
    const sf::Vector2<double> size = screen.getPortionSize();

    cr_assert_float_eq(screen.getBottomLeft().x, -size.x / 2.0, EPSILON);
    cr_assert_float_eq(screen.getBottomLeft().y, -size.y / 2.0, EPSILON);
}

Test(ScreenPortion, portion_size_is_resolution_times_pixel_size)
{
    const ScreenPortion screen(sf::Vector2<std::size_t>{300, 100});

    cr_assert_float_eq(screen.getPortionSize().x, 300 * 0.04, EPSILON);
    cr_assert_float_eq(screen.getPortionSize().y, 100 * 0.04, EPSILON);
}

Test(ScreenPortion, zoom_divides_pixel_size_and_keeps_center)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{400, 200});
    const double pixelSize = screen.getPixelSize();

    screen.applyMove({0.5, -0.25});
    screen.applyZoom(4.0);
    const sf::Vector2<double> center =
        screen.getBottomLeft() + screen.getPortionSize() / 2.0;
    cr_assert_float_eq(screen.getPixelSize(), pixelSize / 4.0, EPSILON);
    cr_assert_float_eq(center.x, 0.5, EPSILON);
    cr_assert_float_eq(center.y, -0.25, EPSILON);
}

Test(ScreenPortion, move_shifts_bottom_left)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{400, 200});
    const sf::Vector2<double> bottomLeft = screen.getBottomLeft();

    screen.applyMove({1.0, 2.0});
    cr_assert_float_eq(screen.getBottomLeft().x, bottomLeft.x + 1.0, EPSILON);
    cr_assert_float_eq(screen.getBottomLeft().y, bottomLeft.y + 2.0, EPSILON);
}

Test(ScreenPortion, null_resolution_throws)
{
    cr_assert_throw(ScreenPortion(sf::Vector2<std::size_t>{0, 10}),
        FractalException);
}

Test(ScreenPortion, null_or_negative_zoom_throws)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{10, 10});
    ScreenPortion other(sf::Vector2<std::size_t>{10, 10});

    cr_assert_throw(screen.applyZoom(0.0), FractalException);
    cr_assert_throw(other.applyZoom(-2.0), FractalException);
}

Test(ScreenPortion, translated_portion_keeps_pixel_size)
{
    const ScreenPortion screen(sf::Vector2<std::size_t>{400, 200});
    const ScreenPortion crop(screen, {0.25, 0.5}, {10, 20});

    cr_assert_float_eq(crop.getPixelSize(), screen.getPixelSize(), EPSILON);
    cr_assert_float_eq(crop.getBottomLeft().x, 0.25, EPSILON);
    cr_assert_float_eq(crop.getBottomLeft().y, 0.5, EPSILON);
    cr_assert_eq(crop.getPpmResolution().x, 10);
    cr_assert_eq(crop.getPpmResolution().y, 20);
}

Test(ScreenPortion, render_has_three_bytes_per_pixel)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{16, 9});

    cr_assert_eq(screen.render().getBytes().size(), 16 * 9 * 3);
}

Test(ScreenPortion, rendering_twice_gives_the_same_bytes)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{16, 9});
    const std::vector<std::uint8_t> first = screen.render().getBytes();

    cr_assert(first == screen.render().getBytes());
}

Test(ScreenPortion, iterations_cannot_go_below_the_minimum)
{
    ScreenPortion reference(sf::Vector2<std::size_t>{16, 9});
    ScreenPortion lowered(sf::Vector2<std::size_t>{16, 9});
    ScreenPortion zeroed(sf::Vector2<std::size_t>{16, 9});
    const std::vector<std::uint8_t> expected = reference.render().getBytes();

    lowered.incrementIter(-1);
    zeroed.incrementIter(-static_cast<int>(Shader::START_MANDLEBROT_ITER));
    cr_assert(lowered.render().getBytes() == expected);
    cr_assert(zeroed.render().getBytes() == expected);
}

Test(MandleBrotShader, pixel_has_three_channels)
{
    cr_assert_eq(Shader::renderPixel({0.0, 0.0}).size(), 3);
}

Test(MandleBrotShader, point_inside_the_set_is_black)
{
    const std::vector<std::uint8_t> black = {0, 0, 0};

    cr_assert(Shader::renderPixel({0.0, 0.0}) == black);
    cr_assert(Shader::renderPixel({-1.0, 0.0}) == black);
}

Test(MandleBrotShader, point_outside_the_set_is_not_black)
{
    const std::vector<std::uint8_t> black = {0, 0, 0};

    cr_assert(Shader::renderPixel({1.5, 1.5}) != black);
}

Test(MandleBrotShader, image_pixel_matches_its_center_coordinates)
{
    const ScreenPortion screen(sf::Vector2<std::size_t>{10, 10});
    const double pixelSize = screen.getPixelSize();
    const sf::Vector2<double> center = {
        screen.getBottomLeft().x + (3 * pixelSize) + (pixelSize / 2),
        screen.getBottomLeft().y + (7 * pixelSize) + (pixelSize / 2)};

    cr_assert(Shader::renderPixel(screen, 3, 7) ==
        Shader::renderPixel(center));
}
