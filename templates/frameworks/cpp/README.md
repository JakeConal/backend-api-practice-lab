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
