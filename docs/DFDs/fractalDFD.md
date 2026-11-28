<!--
EPITECH PROJECT, 2026
fractalDFD.mermaid
File description:
describes how myFractal transforms data to create the screen buffer using
the DFD format (Data Flow Diagram) with mermaid
-->

```mermaid
%% # myFractal Data Flow Diagram (DFD) :
%%
%% ## Legend
<!-- %% The goal of this document is to lay out a program's variable construction as -->
%% extensively as possible by representing how data is transformed in the code.
%% Since this is only broad clarification, some data/processes are irrelevant to
%% it, usually things that are being left out are items out of the scope of the
%% main data transform, like sub features.
%% This document is read as an ordered list of Nodes that each represent a
%% variable and its origins in a vertical graph fashion.

flowchart TD

ORIGIN{"ORIGIN"}
ORIGIN --> ProgramArgs_ctor

subgraph cli_parse %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% cli_parse

args["ProgramArgs : args"]
  %% deps: /
  %% trans:
  ProgramArgs_ctor{"ProgramArgs(argc, argv)"} --> args
  %% brief: the program's arguments
  %% docstring: the program's arguments
%% /args["ProgramArgs : args"]

subgraph fractalArgs["FractalArgs : fractalArgs"]
  fractalArgs_ppmResolution["std::vector<std::size_t> : ppmResolution"]
  fractalArgs_centerOfFrame["std::vector<double> : centerOfFrame"]
  fractalArgs_zoom["double : zoom"]
  fractalArgs_threadCount["std::size_t : threadCount"]
  fractalArgs_flags["char : flags"]
end %% /fractalArgs
  %% deps: args
  %% trans:
  args --> FractalArgs_ctor{"FractalArgs(args)"} --> fractalArgs
  %% brief: the program's arguments parsed
  %% docstring: the program's arguments parsed
%% /fractalArgs["FractalArgs : fractalArgs"]

end %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /cli_parse

subgraph ScreenPortion_construction %%%%%%%%%%%%%%%% ScreenPortion_construction

subgraph initScreenPortion["ScreenPortion : initScreenPortion"]
  initScreenPortion_topLeft["std::vector<double> : topLeft = -2, -2"]
  initScreenPortion_bottomRight["std::vector<double> : bottomRight = 2, 2"]
  initScreenPortion_ppmResolution["std::vector<std::size_t> : ppmResolution"]
end %% /initScreenPortion
  %% deps: fractalArgs.ppmResolution
  %% trans:
  fractalArgs_ppmResolution
    --> ScreenPortion_ctor_init{"ScreenPortion(fractalArgs.ppmResolution)"}
    --> initScreenPortion
  %% brief: the full Mandelbrot set in the right resolution
  %% docstring: the full Mandelbrot set in the right resolution, its
  %% ppmResolution is fractalArgs.ppmResolution
%% /initScreenPortion["ScreenPortion : initScreenPortion"]

translatedScreenPortion["ScreenPortion : translatedScreenPortion"]
  %% deps:
  %%  initScreenPortion
  %%  fractalArgs.zoom
  %%  fractalArgs.centerOfFrame
  %% trans:
  fractalArgs_zoom          --> ScreenPortion_translate
  fractalArgs_centerOfFrame --> ScreenPortion_translate
  initScreenPortion         --> ScreenPortion_translate
  ScreenPortion_translate{"initScreenPortion.translate/fractalArgs.zoom,
    fractalArgs.centerOfFrame)"}
  ScreenPortion_translate --> translatedScreenPortion
  %% brief: the ScreenPortion ready to be rendered
  %% docstring: the zoomed in and moved ScreenPortion
%% /translatedScreenPortion["ScreenPortion : translatedScreenPortion"]

end %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /ScreenPortion_construction

subgraph thread_pool %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% thread_pool

threadPool["ThreadPool : threadPool"]
  %% deps:
  %%  fractalArgs.threadCount
  %% trans:
  fractalArgs_threadCount --> ThreadPool_ctor
  ThreadPool_ctor{"ThreadPool(fractalArgs.threadCount)"}
  ThreadPool_ctor --> threadPool
  %% brief: the thread pool class
  %% docstring: contains the worker threads and a work submission method
%% /threadPool["ThreadPool : threadPool"]

end %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /thread_pool

subgraph rendering %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% rendering

renderer["Renderer : renderer"]
  %% deps:
  %%  fractalArgs.flags
  %%  translatedScreenPortion
  %%  threadPool
  %% trans:
  fractalArgs_flags --> Renderer_ctor
  translatedScreenPortion --> Renderer_ctor
  threadPool --> Renderer_ctor
  Renderer_ctor{"Renderer(fractalArgs.flags, translatedScreenPortion, threadPool)"}
  Renderer_ctor --> renderer
  %% brief: the display class
  %% docstring: handles the communication between the thread pool, the
  %% ScreenPortion and the potential SFML display
%% /renderer["Renderer : renderer"]

end %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /rendering
```