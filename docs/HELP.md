USAGE
    ./myFractal [-c|--center=x,y] [-d|--destsize=w,h] [-z|--zoom=n]
                [-t|--threads=t] [-i|--image=NAME] [-h|--help]

DESCRIPTION
    Shows the Mandelbrot set in a window, or with -i writes a single still
    frame to NAME.ppm (an existing file is overwritten).

OPTIONS
    -c, --center=x,y     point of the complex plane shown at the centre of
                         the view
    -d, --destsize=w,h   size of the final image in pixels (the window, or
                         the image with -i), DEFAULT=1920,1080
    -z, --zoom=n         strictly positive real dividing the default frame,
                         DEFAULT=1 (the whole set)
    -t, --threads=t      number of worker threads, DEFAULT=the number of
                         hardware threads
    -i, --image=NAME     write one frame to NAME.ppm instead of opening a
                         window
    -h, --help           show this help and exit

    The program exits with code 84 when w, h or t is 0, n is 0 or negative,
    a value is not a number, the image name is empty, or an unknown argument
    is given.
