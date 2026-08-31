# C++ Implementation Scaffold

Idiomatic modern C++ (C++20) using a lightweight HTTP framework rather than
hand-rolled sockets, unless a problem specifically practices raw networking.

**Recommended library:** [Crow](https://github.com/CrowCpp/Crow) (header-only,
Flask-like routing, low ceremony) for most problems. Use
[Drogon](https://github.com/drogonframework/drogon) instead for problems
needing built-in async DB drivers, ORM-lite, or WebSocket support at scale.
Document the choice per implementation.

```
cpp/
├── CMakeLists.txt
├── conanfile.txt (or vcpkg.json)   # dependency management
├── Dockerfile
├── docker-compose.yml              # if the problem needs DB/cache/queue
├── README.md                       # how to run, port, build instructions
├── include/
│   └── <problem_slug>/
│       ├── controllers/            # route handlers, thin
│       ├── services/               # business logic
│       ├── repositories/           # DB access abstraction (interface + impl)
│       ├── dto/                    # request/response structs + (de)serialization
│       └── errors/                 # exception types, error envelope helper
├── src/
│   ├── main.cpp                    # app bootstrap, route registration, server start
│   └── ... (mirrors include/ .cpp files)
└── tests/
    └── ... (Catch2 or GoogleTest)
```

## Conventions

- JSON via `nlohmann::json`.
- Business logic kept independent of the HTTP framework's types where
  reasonable, so it's unit-testable without spinning up a server.
- RAII everywhere; no manual `new`/`delete` for anything ownable by a
  smart pointer or container.
- DB access via a thin repository interface (e.g. `IResourceRepository`)
  with a Postgres impl (`libpqxx`) — allows a fake/in-memory impl for tests.
- Error handling: exceptions mapped centrally to the shared JSON error
  envelope at the framework's error-handling hook (Crow: custom 404/500
  handlers + explicit catch in handlers; Drogon: custom exception
  handlers).
- Tests: Catch2 or GoogleTest for unit tests; simple integration tests via
  `httplib`/`cpr` client hitting a running instance in CI.

## Defaults

- C++20, CMake 3.25+, Conan or vcpkg for dependencies (document choice per
  implementation).

## Project Initialization

**Fastest path — copy the ready-made scaffold** (⚠️ not locally
build-verified — no C++ toolchain was available when authoring it; see the
warning in `templates/frameworks/cpp/scaffold/README.md`):
```bash
cp -r templates/frameworks/cpp/scaffold/. problems/NNNN-slug/implementations/cpp
cd problems/NNNN-slug/implementations/cpp
```

**From scratch instead:**

Using vcpkg (recommended on Windows — integrates cleanly with CMake/MSVC):
```bash
mkdir -p problems/NNNN-slug/implementations/cpp
cd problems/NNNN-slug/implementations/cpp

# one-time, if vcpkg isn't already installed on this machine:
# git clone https://github.com/microsoft/vcpkg C:/tools/vcpkg
# C:/tools/vcpkg/bootstrap-vcpkg.bat

mkdir -p include/NNNN_slug/{controllers,services,repositories,dto,errors} src tests

cat > vcpkg.json <<'EOF'
{
  "name": "NNNN-slug",
  "version": "0.1.0",
  "dependencies": ["crow", "nlohmann-json", "catch2"]
}
EOF
```

Minimal `CMakeLists.txt` + `src/main.cpp` to verify the toolchain before
real logic:
```cmake
cmake_minimum_required(VERSION 3.25)
project(NNNN_slug CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Crow CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE Crow::Crow nlohmann_json::nlohmann_json)
```
```cpp
// src/main.cpp
#include <crow.h>

int main() {
    crow::SimpleApp app;
    CROW_ROUTE(app, "/health")([]{ return crow::json::wvalue{{"status", "ok"}}; });
    app.port(8080).multithreaded().run();
}
```

Configure + build against the vcpkg toolchain:
```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/tools/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build
./build/app        # or build/Debug/app.exe on MSVC multi-config generators
```

### Pre-implementation checklist

1. `cmake --build build` succeeds clean, `./build/app` starts, and
   `curl localhost:8080/health` responds before writing real routes.
2. Add a `tests/` target linking Catch2, write one placeholder test, and
   confirm `ctest` (or the built test binary) runs green.
3. If the problem needs Postgres, add `libpqxx` to `vcpkg.json` and wire a
   thin `IResourceRepository` interface + a real impl before writing
   business logic — confirm it can connect to a local/dockerized Postgres
   with a trivial `SELECT 1` before modeling real tables.
4. Wire `nlohmann::json` (de)serialization for one DTO end-to-end (parse a
   request body, echo it back) to confirm the JSON plumbing works.
5. Set up centralized error handling (Crow custom error handlers or a
   catch-all around route bodies) mapping to the shared error envelope
   before writing multiple endpoints, so it's consistent from the start.
6. Only then implement controllers/services/repositories against the
   problem's `openapi.yaml`.
