<!--
-- EPITECH PROJECT, 2026
-- PLANNING.md
-- File description:
-- developer documentation for the myFractal free project
-->

# myFractal planning

Developer documentation: what the program does, how the work is planned, and
the technical notes behind it. The user documentation is `README.md`.

# Description

A threaded Mandelbrot visualiser in SFML. The core of the project is the load
balancing between the worker threads (work stealing). The optimisation is a
bonus, but can be pushed pretty far.

The thread pool and the tiles should stay independent from the Mandelbrot
set, so they can be reused for other fractals or for a ray tracer later.

## Usage

```
myFractal [-c|--center=x,y] [-d|--destsize=w,h] [-z|--zoom=n]
          [-t|--threads=t] [-i|--image=NAME]
```

Every option is optional. The default view shows the whole Mandelbrot set
(its exact frame is TBD).

| Option | Meaning | Default |
|---|---|---|
| `-c`, `--center=x,y` | centre of the view in the complex plane | TBD |
| `-d`, `--destsize=w,h` | final image size (window, or `-i`) | screen (1) |
| `-z`, `--zoom=n` | positive real dividing the default frame | 1 |
| `-t`, `--threads=t` | number of worker threads | auto (2) |
| `-i`, `--image=NAME` | write one frame to `NAME.ppm`, no window | `out.ppm` |

auto 1. 
The size of the physical screen, or 1920x1080 when there is no display.
auto 2.
`std::thread::hardware_concurrency()`; the fallback when it returns 0 is TBD.

The program exits with code 84 when:
-   `w`, `h` or `t` is 0 (upper bounds TBD, see 'Pitfalls');
-   `n` is 0 or negative;
-   a value is not a number, or is `nan` or `inf` (`std::stod` and
    `std::from_chars` accept them, so they need explicit handling);
-   the image name is empty;
-   the frame buffer cannot be allocated.

## How the program runs

1.  The program parses its arguments and creates its pool of worker threads,
    once for the whole run.
2.  It allocates the frame buffer and splits the screen into tiles, which are
    dealt out to the workers. Idle workers steal tiles from busy ones until
    the whole frame is rendered.
3.  With `-i`, the frame is written to the image file, the threads are joined
    and the program exits.
4.  Otherwise, the frame is displayed in the SFML window and the program waits
    for the user's input. Each move or zoom renders a new frame with the same
    pool.
5.  When the window is closed, the threads are joined and the program exits.

## Controls

| Key | Action |
|---|---|
| arrow keys | move left / right / up / down |
| `z` | zoom in, on the centre of the window |
| `s` | zoom out, on the centre of the window |
| `p` | screenshot of the current frame |
| `Esc` | close the window |

Zoom factor and movement step: TBD.

## Rules

-   Input is ignored while a frame is being rendered, screenshots included.
-   Images are binary PPM (P6). An existing file is overwritten.
-   A screenshot is named after the date, the time and a unique id:
    `2026-11-24_14-03-12_<uuid>.ppm`.
-   The window cannot be resized.
-   The maximum iteration count, the escape radius (2) and the colour palette
    are constants.
-   No SFML calls in the worker threads' code.

# Roadmap

Delivery: 11/12.

| Milestone | Dates | Content |
|---|---|---|
| `feat/single_threaded_image_generation` | 25–26/11 | single threaded image |
| `feat/basic_work_stealing` | 29/11–2/12 | simple work stealing stack |
| `feat/window_features` | 1-4/12 | zoom, movement in window, ppm screenshot |
| midterm audit | 4/12 | 10h30-11h |
| `perf/sprint` | 6-9/12 | one benchmark and performance cycle |
| — | 10–11/12 | quality assurance and bonuses |

Still TBD: the SFML version (2.6 or 3.x), to ask at the project launch audit.

# Requirements

-   No processes: everything runs in threads of a single process.
-   A thread should never fail without closing the program: if the program
    should crash, it should cleanly exit if possible.
-   An exception must never escape a worker thread: if it does, the runtime
    calls `std::terminate` (breaks E1 and the clean exit). A worker catches
    the exception, signals the stop, and passes it to the main thread so
    `main` can exit with 84 (see `std::exception_ptr`).
-   A stop switch in the work stack, checked by the workers when they grab new
    work (see 'Pitfalls').
-   RAII locks only.
-   Beware of deadlocks (see 'Pitfalls').
-   Correct thread waiting for the end of the program.
-   The thread pool is created once and reused for every frame.
-   Work stealing, at least a simple version of it (see 'Work stealing').

# Work stealing

Each worker has its own deque. It takes work from one end of its own deque.
When the deque is empty, it picks another worker (the victim) and steals from
the other end, which holds the oldest and usually biggest pieces. This is how
TBB and modern task schedulers work, and a good topic for the presentation.

Balancing then happens by itself, but some policy choices remain (TBD):
-   how the screen is split and dealt out at the start;
-   how small a tile gets before it stops splitting;
-   which victim to pick (random, round-robin, the one with the most work);
-   how much to steal (one tile, or half).

These are pure, thread-free functions that can be unit tested.

Why balancing matters here: a pixel inside the set costs the maximum
iteration count, a pixel far outside costs 2 or 3 iterations, so tiles cost
very different amounts of work and an equal split of the screen balances
badly.

# Pitfalls

-   *Spurious wakeups*: `wait` can return when nobody notified. Always wait
    with a predicate:
    `cv.wait(lock, [&]{ return !queue.empty() || stopping; })`.
-   *Stop switch*: workers sleeping on the condition variable do not check the
    switch until they wake up. Setting the switch must be followed by
    `notify_all`, the `wait` predicate must include the switch, and the switch
    must be read and written safely (atomic, or under the mutex).
-   *Splitting the screen*: we could imagine oversplitting and leaving a
    proportion of the screen unsplit in order to implement work stealing
    (this would improve granularity).
-   *Shutting down the thread pool*.
-   *Lock ordering and deadlocks*.
-   *Thread creation failure*: creating a thread can throw
    `std::system_error` (e.g. a very large `t`). The threads already started
    must be stopped and joined before the error reaches `main`: destroying a
    joinable `std::thread` calls `std::terminate`.
-   *Huge `w`/`h`*: on Linux, a huge allocation often does not throw; the
    process is killed by the out-of-memory killer instead (SIGKILL, not 84).
    An upper bound checked by the parser is the reliable way to get 84.
-   *Precision*: `double` stops working around a view width of ~1e-13
    (pixels become blocks). A zoom limit is TBD; deep zoom is a bonus.

# Development

## Dependencies

-   `g++` with C++20 support, `make`, git
-   SFML, to display the window
-   Criterion, for unit tests
-   `bear`, `clang-tidy` and `clang-format`, for the lint targets
-   ThreadSanitizer, AddressSanitizer, Valgrind (Helgrind, DRD), for the
    concurrency checks

## Build and lint

```sh
make            # build the binary
make re         # full rebuild
make clean      # remove object files
make fclean     # also remove the binary
make lintall    # clang-tidy + clang-format check
make fixall     # apply clang-tidy fixes, then clang-format
```

The lint targets regenerate `compile_commands.json` with `bear`, which means a
full rebuild each time. The Makefile will also have sanitizer builds (a
project exception to the standard Makefile, to note in `CLAUDE.md`).

New `.cpp` files under `src/` are picked up by the Makefile automatically.

## Coding style

Epitech C++ Coding Style (v2.1), summarised in the README and in
`ClaudeStandard/CLAUDE.md`. Unfinished code paths are marked with a `// TODO`
and the `WARN_FEATURE;` macro, both removed before release.

# Testing

-   TDD: unit tests with Criterion.
-   Functional test: `-i` mode with fixed arguments must give the exact same
    `.ppm` (byte for byte) whatever the thread count, and across runs.
-   Window mode is tested by hand.
-   **ThreadSanitizer** (`-fsanitize=thread`) finds data races, and some
    lock-order problems. It can't be combined with AddressSanitizer in the
    same build, so plan separate debug builds.
-   **Helgrind** and **DRD** (Valgrind) are much slower. Helgrind also reports
    lock-order violations, which are potential deadlocks.
-   **Valgrind** (memcheck) for memory errors.

# Profiling and benchmarks

Benchmarks: several renders of fixed reference scenes with fixed thread
counts, averaged, so the results of each sprint can be compared.

Suggested tools:
-   **gprof**: a GNU profiler that gives a flat profile of the program,
    showing the time spent in each function.
-   **perf**: a Linux profiling tool that gives detailed performance data,
    including CPU cycles and cache misses.
-   **Callgrind** (`valgrind --tool=callgrind`) with **KCachegrind**: call
    graph and per-line cost of the program, browsed in a GUI.
-   **Hotspot**: a GUI to browse `perf` recordings (flame graphs).

# Bonuses

-   *OpenGL display*.
-   *Cancel the current frame on input*: the current frame is cancelled and
    the new one starts (stale tiles are dropped). By default, the inputs are
    discarded until the current frame finishes.
-   *Partial rendering and progressive display*: generate an approximate
    render first, then add the details, and display the buffer while it is
    being rendered (`-i` only renders the final pass).
-   *Palettes*: a key to switch palettes in the viewer, and a flag.
-   *Maximum iteration count flag* (constant by default, like the escape
    radius).
-   *Deep zoom*: long double, perturbation (see 'Pitfalls', precision).
-   *Tile load estimator*: estimate the cost of a tile before rendering it.
-   *Crash isolation with processes*: not worth it for the core project.
-   *Optimization flags*: every build uses `-O0`; test what the optimization
    flags change, and the bugs they can surface.
-   *Ask before overwriting an existing ppm*: a file with the same name is
    overwritten by default; the bonus adds a confirmation prompt.
-   *False sharing*: the CPU moves memory between cores in 64-byte blocks
    called cache lines. When two threads write to different bytes of the same
    line, that line keeps bouncing between their cores, and both slow down.
    There's no bug, only lost speed. This can hit the project in two places:
    -   tile edges in the frame buffer: at 3 bytes per pixel, a row of a
        16-pixel-wide tile is 48 bytes, so the rows of two neighbouring tiles
        share cache lines. Fixes: full-width row bands, tile widths that are a
        multiple of 64 bytes, or a local buffer per tile that is copied into
        the frame afterwards.
    -   per-worker data stored side by side, e.g. a `std::vector` of
        per-worker counters (tiles done, steals). Pad each element with
        `alignas(std::hardware_destructive_interference_size)`.

# Presentation (optional)

Concepts:
-   *Amdahl's law*: the serial parts (allocation, writing the PPM) cap the
    speedup.
-   *Load imbalance*: see 'Work stealing'.

Classic problems that make good slides, each mapping onto the project:
-   **Producer–consumer**: the work creation thread and the worker threads.
-   **Sleeping barber**: idle threads that must "yield" and wake when new work
    arrives.
-   **Readers–writers**: changing the frame buffer while it is being read.
-   **Dining philosophers**: any kind of deadlock found in the program's
    execution.

# Reading

-   *C++ Concurrency in Action* (Anthony Williams, 2nd ed.), chapters 4
    and 9.
-   *The Little Book of Semaphores* (Allen Downey, free), the "bounded
    buffer" section.
-   Herb Sutter, *atomic<> Weapons* (talk, 2012).
-   Fedor Pikus, *C++ atomics, from basic to advanced* (CppCon 2017).
-   Jeff Preshing's blog, *Preshing on Programming*.
-   *What Every Programmer Should Know About Memory* (Ulrich Drepper, 2007),
    the sections on caches.

About work stealing:
-   Blumofe & Leiserson, *Scheduling Multithreaded Computations by Work
    Stealing* (1999).
-   Chase & Lev, *Dynamic Circular Work-Stealing Deque* (2005).
-   Sean Parent, *Better Code: Concurrency* (talk).
-   *Operating Systems: Three Easy Pieces*, part II (Concurrency).
-   Paul McKenney, *Is Parallel Programming Hard, And, If So, What Can You Do
    About It?* (more advanced).
