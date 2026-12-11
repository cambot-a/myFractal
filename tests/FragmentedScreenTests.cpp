/*
** EPITECH PROJECT, 2026
** FragmentedScreenTests.cpp
** File description:
** unit tests of FragmentedScreen, checked against ScreenPortion::render
*/

#include "Fractal/FragmentedScreen.hpp"
#include "Fractal/ScreenPortion.hpp"
#include "Fractal/ThreadPool.hpp"

#include <SFML/System/Vector2.hpp>
#include <cstddef>
#include <cstdint>
#include <criterion/criterion.h>
#include <memory>
#include <vector>

/*
** Resolutions:
** - 4x3: smaller than one fragment
** - 288x288: exactly one full fragment (82944 pixels)
** - 466x356: two fragments and a remainder of 10 pixels
** They are picked so that a fragment count computed with the wrong operator
** stays small and does not allocate gigabytes.
*/

static std::vector<std::uint8_t> renderFragmented(
    sf::Vector2<std::size_t> resolution, std::size_t workerCount)
{
    std::unique_ptr<ThreadPool> pool = std::make_unique<ThreadPool>(
        workerCount);
    FragmentedScreen screen(ScreenPortion{resolution});

    return screen.render(pool).getBytes();
}

static std::vector<std::uint8_t> renderReference(
    sf::Vector2<std::size_t> resolution)
{
    ScreenPortion screen(resolution);

    return screen.render().getBytes();
}

Test(FragmentedScreen, screen_smaller_than_a_fragment_has_every_pixel)
{
    cr_assert_eq(renderFragmented({4, 3}, 2).size(), 4 * 3 * 3);
}

Test(FragmentedScreen, screen_of_one_fragment_has_every_pixel)
{
    cr_assert_eq(renderFragmented({288, 288}, 2).size(), 288 * 288 * 3);
}

Test(FragmentedScreen, screen_with_a_remainder_has_every_pixel)
{
    cr_assert_eq(renderFragmented({466, 356}, 2).size(), 466 * 356 * 3);
}

Test(FragmentedScreen, small_screen_matches_the_sequential_render)
{
    cr_assert(renderFragmented({4, 3}, 2) == renderReference({4, 3}));
}

Test(FragmentedScreen, screen_with_a_remainder_matches_the_sequential_render)
{
    cr_assert(renderFragmented({466, 356}, 4) == renderReference({466, 356}));
}

Test(FragmentedScreen, render_does_not_depend_on_the_worker_count)
{
    cr_assert(renderFragmented({466, 356}, 1) ==
        renderFragmented({466, 356}, 8));
}

Test(FragmentedScreen, rendering_twice_gives_the_same_bytes)
{
    std::unique_ptr<ThreadPool> pool = std::make_unique<ThreadPool>(2);
    FragmentedScreen screen(ScreenPortion{sf::Vector2<std::size_t>{8, 4}});
    const std::vector<std::uint8_t> first = screen.render(pool).getBytes();

    cr_assert(first == screen.render(pool).getBytes());
}

Test(FragmentedScreen, zoom_move_and_iterations_are_applied)
{
    std::unique_ptr<ThreadPool> pool = std::make_unique<ThreadPool>(2);
    FragmentedScreen screen(ScreenPortion{sf::Vector2<std::size_t>{8, 4}});
    ScreenPortion reference(sf::Vector2<std::size_t>{8, 4});

    (void)screen.render(pool);
    screen.applyZoom(2.0);
    screen.applyMove({-0.5, 0.25});
    screen.incrementIter(20);
    reference.applyZoom(2.0);
    reference.applyMove({-0.5, 0.25});
    reference.incrementIter(20);
    cr_assert(screen.render(pool).getBytes() == reference.render().getBytes());
}
