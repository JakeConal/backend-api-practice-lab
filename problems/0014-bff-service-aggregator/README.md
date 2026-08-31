# 0014 - BFF Service Aggregator

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a Backend-For-Frontend (BFF) that aggregates data from two
independent upstream services into a single response shaped for one
client screen — the classic "one screen needs data from three
microservices" problem. You'll stand up two trivial upstream mock
services (`users-service`, `orders-service`) and a BFF that calls both
concurrently, combines their results, and handles partial upstream
failure gracefully instead of failing the whole request.

## 2. Functional Requirements

- [ ] Stand up a minimal `users-service`: `GET /users/{id}` returns basic
      profile info
- [ ] Stand up a minimal `orders-service`: `GET /users/{id}/orders`
      returns that user's recent orders
- [ ] Build the BFF's `GET /dashboard/{userId}` endpoint: calls both
      upstream services **concurrently** (not sequentially) and returns a
      combined shape
- [ ] If one upstream fails (5xx/timeout) but the other succeeds, the BFF
      still returns 200 with the successful data and a per-section error
      flag — never fail the whole dashboard because one section broke
- [ ] Apply a timeout to each upstream call (e.g. 2s) so one slow
      dependency can't hang the whole BFF request
- [ ] Cache upstream responses briefly (e.g. 30s) to avoid hammering
      upstreams on repeated dashboard loads for the same user

## 3. API Endpoints

### Upstream: users-service (separate process/port)

| Method | Path | Description |
|---|---|---|
| GET | `/users/{id}` | Get basic user profile |

### Upstream: orders-service (separate process/port)

| Method | Path | Description |
|---|---|---|
| GET | `/users/{id}/orders` | Get a user's recent orders |

### BFF (the actual problem under test)

| Method | Path | Description |
|---|---|---|
| GET | `/dashboard/{userId}` | Aggregated dashboard: profile + recent orders |

## 4. Request / Response Examples

### Dashboard — both upstreams healthy

```http
GET /dashboard/u1
```

`200 OK`:
```json
{
  "user_id": "u1",
  "profile": { "status": "ok", "data": { "name": "Alice", "email": "alice@example.com" } },
  "orders": { "status": "ok", "data": [{ "id": "o1", "total": 42.5 }] }
}
```

### Dashboard — orders-service down, profile still returned

`200 OK`:
```json
{
  "user_id": "u1",
  "profile": { "status": "ok", "data": { "name": "Alice", "email": "alice@example.com" } },
  "orders": { "status": "error", "error": "upstream_unavailable" }
}
```

### Dashboard — both upstreams fail

`200 OK` (still 200 — the BFF itself worked; both sections show `error`):
```json
{
  "user_id": "u1",
  "profile": { "status": "error", "error": "upstream_timeout" },
  "orders": { "status": "error", "error": "upstream_unavailable" }
}
```

## 5. Constraints

- The two upstream calls from the BFF must run **concurrently**, not
  sequentially — this is the core exercise. Sequential calls with the
  same total timeout budget is treated as an incorrect implementation for
  this problem's purposes.
- Per-upstream timeout: 2s (configurable). A timeout is treated the same
  as any other failure — partial response, not a full 5xx.
- Cache TTL: ~30s per `userId` per upstream, so hammering `/dashboard/u1`
  repeatedly doesn't hammer the upstreams — document your cache key/scope
  choice.
- The BFF itself only returns non-200 for its *own* failures (e.g.
  malformed `userId`), never merely because an upstream failed.

## 6. Suggested Database Schema

No persistent schema required — upstream services can serve fixture/seed
data from memory, and the BFF's cache is ephemeral (in-memory map or
Redis with TTL).

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Both upstreams healthy | 200, both sections `status: "ok"` with data |
| 2 | orders-service returns 500 | 200, `profile.status: "ok"`, `orders.status: "error"` |
| 3 | users-service times out | 200, `profile.status: "error"`, `orders` unaffected |
| 4 | Both upstreams down | 200, both sections `status: "error"` (BFF itself still responds) |
| 5 | Concurrent call timing | Total BFF response time is close to `max(profile_call, orders_call)`, not their sum — verifies concurrency, not sequential calls |
| 6 | Repeated dashboard call within cache TTL | Second call doesn't re-hit upstreams (verify via upstream call counters/logs) |
| 7 | Repeated dashboard call after cache TTL expires | Upstreams are called again |
| 8 | Unknown/malformed `userId` | BFF's own validation error, distinct from an upstream "not found" |

## 8. Difficulty Level

🟠 Advanced — requires real concurrent HTTP calls with per-call timeouts,
graceful partial-failure aggregation, and response caching — composing
three non-trivial concerns rather than one, matching the Advanced rubric
in `docs/difficulty-levels.md`.

## 9. Concepts Practiced

`microservices-communication`, `error-handling`, `caching`,
`system-design` (partial failure handling, timeout budgets)

## Stretch Goals (optional)

- Add a circuit breaker per upstream: after N consecutive failures, skip
  calling that upstream for a cool-down period and return `error`
  immediately instead of waiting out the timeout every time.
- Add `observability`: per-upstream latency and failure-rate logging.
- Add a third upstream (e.g. `recommendations-service`) to practice
  aggregating more than two concurrent calls.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
