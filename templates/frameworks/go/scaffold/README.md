# Go API Scaffold

Working starter: `chi` router, layered `handler -> service -> store`,
in-memory example resource, health check, shared error envelope, and one
test file — copy this whole folder as the starting point for a new
`implementations/go/` and rename the module.

## Setup

```bash
cp -r templates/frameworks/go/scaffold/. problems/NNNN-slug/implementations/go
cd problems/NNNN-slug/implementations/go
go mod edit -module github.com/<your-username>/NNNN-slug
# update the import paths in cmd/api/main.go and internal/**/*.go to match
go mod tidy
cp .env.example .env
```

## Run

```bash
go run ./cmd/api
curl localhost:8080/health
```

## Test

```bash
go test ./...
```

## What's included

- `cmd/api/main.go` — wiring only (config, router, server start)
- `internal/config` — env-var driven config
- `internal/handler` — chi router + thin HTTP handlers (+ tests)
- `internal/service` — business logic
- `internal/store` — persistence interface + in-memory implementation
- `internal/model` — domain structs
- `internal/httpx` — shared error-envelope + JSON response helpers
- `Dockerfile` — multi-stage, distroless runtime image
- `.env.example`

## Next steps for a real problem

1. Rename `ExampleResource`/`ExampleStore`/`ExampleService` to the
   problem's real domain.
2. Swap `MemoryExampleStore` for a real backend (Postgres via `pgx`, Redis,
   etc.) implementing the same `store.ExampleStore`-shaped interface.
3. Add a `docker-compose.yml` here if the problem needs a DB/cache.
4. Build out routes to match the problem's `openapi.yaml` exactly.

See `templates/frameworks/go/README.md` for full conventions and the
pre-implementation checklist.
