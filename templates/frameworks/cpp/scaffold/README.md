# C++ API Scaffold

Starter: Crow-based HTTP layer, `services/controllers/model/errors` split
matching `templates/frameworks/cpp/README.md`'s conventions, an in-memory
example service with thread-safe access, health check, shared error
envelope, and Catch2 unit tests — copy this whole folder as the starting
point for a new `implementations/cpp/`.

> ⚠️ **Not locally build-verified.** Unlike the Go, FastAPI, and Spring
> Boot scaffolds in this repo (all built and tested live before being
> committed), no C++ toolchain (`cmake`, `g++`/`clang++`, `vcpkg`) was
> available in the environment this was authored in. The code follows
> standard, well-established Crow/nlohmann-json/Catch2 usage patterns, but
> **build it yourself and fix any compiler errors before trusting it** —
> see the CMake/vcpkg commands below for the actual build. If you hit
> issues, please report them so this scaffold can be corrected.

## Setup

```bash
cp -r templates/frameworks/cpp/scaffold/. problems/NNNN-slug/implementations/cpp
cd problems/NNNN-slug/implementations/cpp

# one-time, if vcpkg isn't already installed on this machine:
# git clone https://github.com/microsoft/vcpkg C:/tools/vcpkg
# C:/tools/vcpkg/bootstrap-vcpkg.bat   (or bootstrap-vcpkg.sh on Linux/macOS)
```

## Build

```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/tools/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build
```

## Run

```bash
./build/app        # or build/Debug/app.exe on MSVC multi-config generators
curl localhost:8080/health
curl -X POST localhost:8080/examples -d '{"name":"hello"}'
```

## Test

```bash
cmake --build build --target scaffold_tests
ctest --test-dir build
```

## What's included

- `include/scaffold/model/example.hpp` — domain struct
- `include/scaffold/errors/` — domain exceptions + shared error-envelope helper
- `include/scaffold/services/example_service.hpp` + `src/services/example_service.cpp`
  — thread-safe in-memory service
- `include/scaffold/controllers/` + `src/controllers/` — Crow route registration
- `src/main.cpp` — app bootstrap, route registration, server start
- `tests/example_service_test.cpp` — Catch2 unit tests
- `vcpkg.json` — Crow, nlohmann-json, Catch2 dependencies
- `Dockerfile` — multi-stage build using a C++ devcontainer base image + vcpkg

## Next steps for a real problem

1. Rename `Example*`/`example_*` to the problem's real domain.
2. Swap the in-memory `unordered_map` in `ExampleService` for a real
   repository backed by `libpqxx` (add it to `vcpkg.json`) once a problem
   needs real persistence.
3. Add a `docker-compose.yml` here if the problem needs a DB/cache.
4. Build out controllers to match the problem's `openapi.yaml`.
5. Replace the scaffold's minimal hand-rolled UUID generator with a real
   UUID library (e.g. `stduuid`) for anything beyond a demo.

See `templates/frameworks/cpp/README.md` for full conventions and the
pre-implementation checklist.
