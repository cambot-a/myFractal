/*
** EPITECH PROJECT, 2026
** ScreenPtionFragmentTests.cpp
** File description:
** unit tests of ScreenPtionFragment, checked against ScreenPortion::render
*/

#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ScreenPtionFragment.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <cstdint>
#include <criterion/criterion.h>
#include <vector>

static std::vector<std::uint8_t> renderSlice(ScreenPortion &screen,
    std::size_t index, std::size_t size)
{
    const Render render = screen.render();
    const std::vector<std::uint8_t> &bytes = render.getBytes();

    return {bytes.begin() + static_cast<std::ptrdiff_t>(index * 3),
        bytes.begin() + static_cast<std::ptrdiff_t>((index + size) * 3)};
}

static std::vector<std::uint8_t> renderFragment(const ScreenPortion &screen,
    std::size_t index, std::size_t size)
{
    ScreenPtionFragment fragment(screen, index, size);

    fragment.renderFragment();
    return fragment.extractRenderedMemory();
}

Test(ScreenPtionFragment, fragment_has_three_bytes_per_pixel)
{
    const ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    cr_assert_eq(renderFragment(screen, 0, 5).size(), 5 * 3);
}

Test(ScreenPtionFragment, single_pixel_fragment_renders)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    cr_assert(renderFragment(screen, 0, 1) == renderSlice(screen, 0, 1));
}

Test(ScreenPtionFragment, first_line_matches_the_full_render)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    cr_assert(renderFragment(screen, 0, 8) == renderSlice(screen, 0, 8));
}

Test(ScreenPtionFragment, whole_screen_fragment_matches_the_full_render)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    cr_assert(renderFragment(screen, 0, 32) == renderSlice(screen, 0, 32));
}

Test(ScreenPtionFragment, fragment_starting_mid_line_matches_the_full_render)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    cr_assert(renderFragment(screen, 10, 12) == renderSlice(screen, 10, 12));
}

Test(ScreenPtionFragment, fragment_ending_on_the_last_pixel_matches)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    cr_assert(renderFragment(screen, 27, 5) == renderSlice(screen, 27, 5));
}

Test(ScreenPtionFragment, fragment_uses_the_screen_iteration_count)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    screen.incrementIter(50);
    cr_assert(renderFragment(screen, 0, 32) == renderSlice(screen, 0, 32));
}

Test(ScreenPtionFragment, fragment_follows_zoom_and_move)
{
    ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});

    screen.applyMove({-0.75, 0.1});
    screen.applyZoom(3.0);
    cr_assert(renderFragment(screen, 3, 20) == renderSlice(screen, 3, 20));
}

Test(ScreenPtionFragment, extracting_empties_the_fragment)
{
    const ScreenPortion screen(sf::Vector2<std::size_t>{8, 4});
    ScreenPtionFragment fragment(screen, 0, 8);

    fragment.renderFragment();
    (void)fragment.extractRenderedMemory();
    cr_assert(fragment.extractRenderedMemory().empty());
}
