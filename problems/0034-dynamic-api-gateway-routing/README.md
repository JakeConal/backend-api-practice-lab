# 0034 - Dynamic API Gateway Routing

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a minimal API gateway: routes are configured dynamically (via an
admin API, not hardcoded/redeployed) mapping an incoming path pattern to
an upstream service URL, with per-route request transformation
(header injection) and response caching. Stand up 1-2 trivial upstream
mock services to route to. This is a scoped version of what
Kong/Envoy/API Gateway products do.

## 2. Functional Requirements

- [ ] Admin: create a route mapping `path_prefix` → `upstream_url` (+
      optional header injection rules)
- [ ] Any incoming request matching a configured `path_prefix` is proxied
      to the corresponding upstream, with the prefix stripped before
      forwarding (or preserved — document your choice)
- [ ] Requests not matching any route return 404 from the gateway itself
- [ ] Route changes take effect immediately for new requests — no
      restart/redeploy required (verify by adding a route and calling it
      without restarting the gateway process)
- [ ] Optional per-route response caching (TTL-based) for GET requests
- [ ] Admin: list/update/delete routes

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/admin/routes` | Create a route |
| GET | `/admin/routes` | List routes |
| PUT | `/admin/routes/{id}` | Update a route |
| DELETE | `/admin/routes/{id}` | Delete a route |
| ANY | `/{...path}` | Gateway's catch-all: proxied per matching route |

## 4. Request / Response Examples

### Create a route

```http
POST /admin/routes
{ "path_prefix": "/api/users", "upstream_url": "http://localhost:9001", "inject_headers": { "X-Gateway": "true" }, "cache_ttl_seconds": 0 }
```
`201 Created`: echoes the route with a generated `id`.

### Proxied call

```http
GET /api/users/42
```
Gateway forwards to `http://localhost:9001/42` (prefix stripped) with the
injected header added, and returns the upstream's response unmodified
(status, body, relevant headers).

### No matching route

`404 Not Found`:
```json
{ "error": { "code": "NO_ROUTE_MATCHED", "message": "No route configured for path /unknown", "details": {} } }
```

## 5. Constraints

- Route matching: longest-prefix-match wins if multiple routes could
  match the same path.
- Injected headers are added/overwritten on the outgoing request to the
  upstream, never removed from what the client sent unless explicitly
  configured to strip.
- Caching (if `cache_ttl_seconds > 0`): only applied to GET requests, keyed
  by full path + query string, respecting the configured TTL.
- Route CRUD changes must be observable by the very next proxied request
  — no caching of the route table itself beyond what's needed for
  reasonable read performance (e.g. an in-memory map refreshed on write is
  fine; a route table that only reloads every 60s is not, for this
  problem's correctness bar).

## 6. Suggested Database Schema

```sql
CREATE TABLE routes (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    path_prefix VARCHAR(255) UNIQUE NOT NULL,
    upstream_url TEXT NOT NULL,
    inject_headers JSONB,
    cache_ttl_seconds INTEGER NOT NULL DEFAULT 0,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a route, then call a matching path | Request proxied to upstream, response passed through |
| 2 | Call a path with no matching route | 404 from the gateway |
| 3 | Two overlapping prefixes (`/api` and `/api/users`) | Longest match (`/api/users`) wins |
| 4 | Injected header present on the upstream-received request | Verified via upstream echoing received headers back |
| 5 | Add a new route, immediately call it (no restart) | Succeeds — confirms dynamic reload |
| 6 | GET with caching enabled, called twice within TTL | Second call doesn't re-hit upstream (verify via upstream call counter) |
| 7 | Delete a route, then call its path | 404 |

## 8. Difficulty Level

🟠 Advanced — dynamic runtime configuration, prefix-matching routing
logic, and per-route caching compose several concerns not present in a
typical single-purpose API.

## 9. Concepts Practiced

`microservices-communication`, `caching`, `system-design`,
`api-validation`, `error-handling`

## Stretch Goals (optional)

- Add per-route `rate-limiting`.
- Add request/response body transformation, not just headers.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
