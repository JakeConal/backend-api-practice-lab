# Go Implementation Scaffold

Idiomatic Go layout — deliberately flatter than the Java-style scaffold.
Avoid over-layering (no forced "repository interface for everything" unless
the problem actually needs swappable persistence for testing).

```
go/
├── go.mod / go.sum
├── Dockerfile
├── docker-compose.yml           # if the problem needs DB/cache/queue
├── README.md                    # how to run, port, env vars
├── cmd/
│   └── api/
│       └── main.go              # wiring only: config, deps, router, server start
└── internal/
    ├── handler/                 # HTTP handlers (net/http, chi, gin, fiber - pick one, document choice)
    ├── service/                 # business logic (plain structs + methods)
    ├── store/                   # persistence: postgres/, redis/, memory/ (interface + impls)
    ├── model/                   # domain structs
    └── httpx/                   # shared: error envelope writer, middleware, request decoding
```

Tests live next to the code they test (`handler/todo_handler_test.go`), Go
convention — no separate `test/` tree.

## Conventions

- No forced dependency-injection framework — constructor functions
  (`NewService(store Store) *Service`) are enough at this scale.
- `store` package exposes small interfaces (`type TodoStore interface {...}`)
  so handlers/services can be tested against an in-memory fake without a
  real DB.
- Router: pick one of `net/http` (1.22+ enhanced ServeMux), `chi`, `gin`, or
  `fiber` per problem and say which in the implementation's own README —
  don't force one framework repo-wide.
- Error handling: a small `httpx.WriteError(w, code, message)` helper
  producing the shared error envelope; no panics across handler boundaries.
- Config via environment variables + a tiny `internal/config` package or
  `envconfig`-style struct, not global vars.
- Tests: standard `testing` package + `testify` for assertions;
  `httptest` for handler tests; Testcontainers-go for integration tests
  needing a real DB.

## Defaults

- Go 1.22+, Go modules, no vendoring unless the problem specifically
  practices offline/vendored builds.
