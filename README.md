# dengioo

A cross-platform game engine written in C, with an OpenGL renderer, an
entity-component scene graph, and two scripting backends. It builds for
Windows, Linux and Android from one CMake tree.

The engine is split into libraries that can be used on their own. Only
dengioo-utils is mandatory; link the rest as you need it.

## Layout

    lib/dengioo-utils    logging, threads, timers, filesystem, streams,
                         zip reading, config serialization, dynamic loading
    lib/dengioo-core     windowing, GL context, shaders, textures, materials,
                         framebuffers, lighting, cameras, input, primitives
    lib/dengioo-model    model loading
    lib/dengioo-scene    entity component system and scene management
    lib/dengioo-script   Python and NSL scripting
    lib/dengioo-gui      gui rendering and font handling
    glue/                single header that pulls the modules together
    nsl/                 example native scripts and optional integrations
    main/dengitor        the editor
    tests/               example programs, one per subsystem
    deps/                vendored third party sources

## Rendering

Rendering is OpenGL through glad. The context backend is picked at configure
time: WGL on Windows, GLX with X11 on Linux, EGL on Android. Lighting covers
directional, point and spot lights. 3D shadow maps are supported but cost a
lot, so they sit behind a build option.

## Scenes

A scene holds entities. An entity carries a transform and optionally a mesh,
camera or light component. Components are allocated separately and attached,
so an entity only pays for what it actually uses.

## Scripting

Two backends behind one interface.

Python works by embedding CPython. Engine modules for scene, input, logging,
timers and the filesystem are exposed to script code.

NSL is the "native shared library" path. A script compiles to a shared object
with a .nsl suffix and is loaded at runtime through the engine dynamic library
layer. Slower to iterate on than Python, but there is no interpreter in the
way. See tests/ and nsl/ for working examples of both.

## Building

    mkdir build && cd build
    cmake ..
    make -j4

Build options are at the top of CMakeLists.txt. Scripting, the test programs,
shadows, multithreading and the debug facilities can each be switched off.

## Fuzzing

fuzz/ holds libFuzzer harnesses for the zip reader and the config
deserializer. They are built by .clusterfuzzlite/build.sh, which compiles the
dengioo-utils layer directly rather than going through CMake. Seed corpora for
each harness live in fuzz/corpus/.

## License

zlib License. See LICENSE.md for details.