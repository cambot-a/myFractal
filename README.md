<!--
-- EPITECH PROJECT, 2026
-- README.md
-- File description:
-- the user documentation for the myFractal free project
-->

# myFractal

A threaded fractal visualizer

## Description

**`myFractal [-c|--center=x,y] [-d|--destsize=w,h] [-z|--zoom=n]
[-t|--threads=t] [-i|--image=NAME]`** opens a window showing the Mandelbrot
set, or, with `-i`, writes a single still frame to a `.ppm` file.

### How the program runs

1.  The program parses its arguments and creates its pool of worker threads,
    once for the whole run.
2.  It allocates the frame buffer and splits the screen into tiles, which are
    dealt out to the workers. Idle workers steal tiles from busy ones (work
    stealing) until the whole frame is rendered.
3.  With `-i`, the frame is written to the image file, the threads are joined
    and the program exits.
4.  Otherwise, the frame is displayed in the sfml window and the program waits
    for the user's input. Each move or zoom renders a new frame with the same
    pool.
5.  When the window is closed, the threads are joined and the program exits.

### Controls

| Key        | Action                                |
| ---------- | ------------------------------------- |
| arrow keys | move left / right / up / down         |
| `z`        | zoom in, on the centre of the window  |
| `s`        | zoom out, on the centre of the window |
| `p`        | screenshot of the current frame       |
| `Esc`      | close the window                      |

### Rules

- Input is ignored while a frame is being rendered, screenshots included.
- A screenshot is saved as a binary PPM (P3) named after the date, the time
  and a unique id: `2026-11-24_14-03-12_<uuid>.ppm`.
- The window cannot be resized.
- The maximum iteration count, the escape radius and the colour palette are
  fixed.

## Getting Started

### Dependencies

- `g++` with C++20 support, and `make`
- git
- [SFML](https://www.sfml-dev.org/) 2.6 (tested with 2.6.1, `libsfml-dev` on
  Ubuntu), to display the window
- [Criterion](https://github.com/Snaipe/Criterion), for unit tests (planned)
- `bear`, `clang-tidy` and `clang-format`, for the lint targets

### Installing

```sh
git clone git@github.com:cambot-a/myFractal.git
cd myFractal
```

### Building

```sh
make                 # build the binary
make re              # full rebuild
make clean / fclean  # remove object files / also remove the binary
```

### Running

```sh
./myFractal [-c|--center=x,y] [-d|--destsize=w,h] [-z|--zoom=n]
            [-t|--threads=t] [FLAGS...]
```

Every option is optional. The default view shows the whole Mandelbrot set
(its exact frame is TBD).

- `-c|--center=x,y` : the point of the complex plane shown at the centre of
  the view. DEFAULT=TBD
- `-d|--destsize=w,h` : the size of the final image: the window, or the image
  with `-i`, in pixels. DEFAULT=the size of the physical screen, or 1920x1080
  when there is no display
- `-z|--zoom=n` : a positive real number that divides the default frame:
  `2` shows a frame half as wide, `0.5` one twice as wide. DEFAULT=1 (the
  whole set)
- `-t|--threads=t` : the number of worker threads.
  DEFAULT=`std::thread::hardware_concurrency()` (fallback TBD)

FLAGS:

- `-i|--image=NAME` : instead of opening a window, generate a single still
  frame in the "NAME.ppm" file, as a binary PPM (P3). DEFAULT=out.ppm. An
  existing file is overwritten.

The program exits with code `84` when:

- `w`, `h` or `t` is 0 (upper bounds TBD);
- `n` is 0 or negative;
- a value is not a number, or is `nan` or `inf`;
- the image name is empty;
- the frame buffer cannot be allocated.

On error, the program exits with code `84`.

### Project layout

```sh
include/                  headers
  Exceptions/             exception types
  ...                     other header files
src/                      the source files and main
  SharedSrc/*.cpp         potential library code
  MyFractal/*.cpp         program sources stored in categories
  main.cpp                the main
libs/                     the author's personal static and dynamic libraries
tests/                    unit and functional tests
```

New `.cpp` files under `src/` are picked up by the Makefile automatically.

### Linting

```sh
make lintall    # clang-tidy + clang-format check
make fixall     # apply clang-tidy fixes, then clang-format
```

These targets regenerate `compile_commands.json` with `bear`, which means a
full rebuild each time.

### Tests

Development follows TDD:

- **Unit tests** use Criterion.
- **Functional tests** check the program's output, the way an automated
  grader would: with `-i` and fixed arguments, the image must be the same,
  byte for byte, whatever the thread count, and across runs.
- The window mode is tested by hand.
- Data races and deadlocks are checked with ThreadSanitizer and Helgrind.

### Coding style

The code follows the **Epitech C++ Coding Style (v2.1)**. `.clang-format` and
`.clang-tidy` check part of it. The main rules:

- **Files**
  - Every file starts with the Epitech header.
  - One class per file, named after the class.
  - File and folder names in PascalCase.
  - `#ifndef` include guards, never `#pragma once`.
- **Naming**
  - Classes and types in PascalCase.
  - Functions in camelCase, containing a verb.
  - Variables in camelCase.
  - Macros, global constants and enum values in UPPER_CASE.
  - Private members end with `_`.
- **Design**
  - No free functions except `main`.
  - All attributes are private.
  - RAII: an object is usable as soon as it is constructed, with no `init()`
    call.
  - `const` wherever possible.
- **Functions**
  - At most 20 lines, 80 columns and 5 parameters.
  - No comments inside function bodies.
  - Objects are passed by reference.
- **Errors**
  - Never call `exit`/`abort`.
  - Throw exceptions from `include/Exceptions/`, and catch them in `main`.

While features are being written, unfinished code paths are marked with a
`// TODO` and the `WARN_FEATURE;` macro. The macro prints the file, line and
function to `stderr`. Both are removed before release.

### Roadmap

| Milestone                               | Dates      | Content                             |
| --------------------------------------- | ---------- | ----------------------------------- |
| `feat/single_threaded_image_generation` | 25-26/11   | single threaded image               |
| `feat/basic_work_stealing`              | 29/11-2/12 | simple work stealing stack          |
| `feat/window_features`                  | 1-4/12     | zoom, moves, ppm screenshot         |
| midterm audit                           | 4/12       | 10h30-11h                           |
| `perf/sprint`                           | 6-9/12     | one benchmark and performance cycle |
| —                                       | 10-11/12   | quality assurance and bonuses       |

Delivery: 11/12.

### AI usage

Under the project rules, no AI-generated code is used for the implementation.
AI may draft documentation (READMEs, Doxygen comments), which the author then
reviews and rewrites.

## Help

No issues reported yet.

## Authors

Armand Cambot
GitHub: [@cambot-a](https://github.com/cambot-a)
LinkedIn: [@Armand Cambot][linkedin]

[linkedin]: https://www.linkedin.com/in/armand-cambot-epitech-developper/

## Version History

This is the pre-release.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file
for details.

## Acknowledgments

- [README-Template.md][template]

[template]: https://gist.github.com/DomPizzie/7a5ff55ffa9081f2de27c315f5018afc
