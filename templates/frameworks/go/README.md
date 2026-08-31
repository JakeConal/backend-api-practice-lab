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

## Project Initialization

**Fastest path — copy the ready-made, verified scaffold:**
```bash
cp -r templates/frameworks/go/scaffold/. problems/NNNN-slug/implementations/go
cd problems/NNNN-slug/implementations/go
go mod edit -module github.com/<your-username>/NNNN-slug
go mod tidy
```
See `templates/frameworks/go/scaffold/README.md` for what's included and
next steps. This scaffold is locally build/test/run verified.

**From scratch instead:**

```bash
mkdir -p problems/NNNN-slug/implementations/go
cd problems/NNNN-slug/implementations/go

go mod init github.com/<your-username>/NNNN-slug   # module path is yours to pick

mkdir -p cmd/api internal/{handler,service,store,model,httpx}

# pick ONE router and add it, document the choice in this folder's own README:
go get github.com/go-chi/chi/v5        # lightweight, idiomatic (recommended default)
# go get github.com/gin-gonic/gin      # or
# go get github.com/gofiber/fiber/v2

# common extras as needed per problem:
go get github.com/stretchr/testify              # test assertions
go get github.com/golang-jwt/jwt/v5             # JWT auth problems
go get github.com/jackc/pgx/v5                  # Postgres driver
go get github.com/redis/go-redis/v9             # caching/rate-limiting problems
```

Minimal `cmd/api/main.go` to verify the skeleton before writing real logic:
```go
package main

import (
    "log"
    "net/http"
)

func main() {
    mux := http.NewServeMux()
    mux.HandleFunc("GET /health", func(w http.ResponseWriter, r *http.Request) {
        w.WriteHeader(http.StatusOK)
        w.Write([]byte(`{"status":"ok"}`))
    })
    log.Println("listening on :8080")
    log.Fatal(http.ListenAndServe(":8080", mux))
}
```

### Pre-implementation checklist

1. `go run ./cmd/api` then `curl localhost:8080/health` — confirm the
   skeleton runs before adding real routes.
2. `go vet ./...` and `gofmt -l .` clean.
3. If the problem needs a DB/cache, copy a `docker-compose.yml` here,
   `docker compose up -d`, and confirm the app can connect using env-var
   driven config (`DATABASE_URL`, `REDIS_ADDR`, etc.) — never hardcode
   connection strings.
4. Add a `Makefile` or a couple of `go run`/`go test` one-liners in this
   folder's README so running it later doesn't require re-deriving flags.
5. Write one placeholder handler test with `httptest` to confirm the test
   setup works, then build out real handlers/services/store against the
   problem's `openapi.yaml`.
