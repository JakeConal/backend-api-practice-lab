# 0039 - API Versioning Gateway

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a single resource (a "user profile") exposed under **two**
simultaneous API versions with a genuine breaking change between them
(e.g. v1 has one `name` field, v2 splits it into `first_name`/`last_name`)
— both versions backed by the *same* underlying data, so a write via
either version is visible correctly (and correctly transformed) via the
other. This problem is about the mechanics of supporting breaking changes
without forking your whole backend.

## 2. Functional Requirements

- [ ] `GET/PUT /v1/profiles/{id}` — legacy shape: `{ "name": "Alice Smith" }`
- [ ] `GET/PUT /v2/profiles/{id}` — new shape: `{ "first_name": "Alice",
      "last_name": "Smith" }`
- [ ] Both versions read/write the **same** underlying stored profile —
      a v1 write must be correctly reflected when read via v2, and vice
      versa (requires a defined, documented name-splitting/joining rule)
- [ ] Version selected via URL path (`/v1/...` vs `/v2/...`) — implement
      via a shared internal domain model + a thin per-version
      adapter/transformer layer, not two duplicated full implementations
- [ ] `GET /v1/profiles/{id}` on data that only makes sense in v2 terms
      (e.g. no derivable single `name`) still returns a best-effort
      combined value, never an error
- [ ] Expose an endpoint reporting which versions are supported and which
      (if any) are deprecated

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET/PUT | `/v1/profiles/{id}` | Legacy shape |
| GET/PUT | `/v2/profiles/{id}` | New shape |
| GET | `/versions` | Supported/deprecated version info |

## 4. Request / Response Examples

### v1 read

`200 OK`:
```json
{ "id": "p1", "name": "Alice Smith" }
```

### v2 read of the same profile

`200 OK`:
```json
{ "id": "p1", "first_name": "Alice", "last_name": "Smith" }
```

### v2 write, then v1 read

```http
PUT /v2/profiles/p1
{ "first_name": "Alicia", "last_name": "Smith" }
```
Subsequent `GET /v1/profiles/p1` → `{ "id": "p1", "name": "Alicia Smith" }`.

### Versions info

```json
{ "versions": [{ "version": "v1", "deprecated": true, "sunset_date": "2027-01-01" }, { "version": "v2", "deprecated": false }] }
```

## 5. Constraints

- Underlying storage holds the "richer" shape (first/last name
  separately) — v1 is a derived/transformed view, not a second source of
  truth, to guarantee consistency between versions.
- Name-splitting rule for v1 writes (`"Alice Smith"` → first/last):
  document your exact algorithm (e.g. split on first whitespace) and its
  known limitations (multi-word last names, single-word names) rather
  than pretending it's lossless.
- Adding a hypothetical v3 later should require only a new
  adapter/transformer, not touching v1/v2 code — structure your
  implementation to make this claim true, not just assert it in prose.

## 6. Suggested Database Schema

```sql
CREATE TABLE profiles (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    first_name VARCHAR(100) NOT NULL,
    last_name VARCHAR(100) NOT NULL
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create/write via v1, read via v1 | Matches what was written |
| 2 | Same profile, read via v2 | Correctly split into first/last per your documented rule |
| 3 | Write via v2, read via v1 | Correctly joined `"First Last"` |
| 4 | Write via v1 with a single-word name | v1/v2 behave per your documented edge-case rule (e.g. last_name empty) |
| 5 | Round-trip: v1 write → v2 read → v2 write back unchanged → v1 read | Final v1 read matches the original v1 write (no data corruption across the round trip) |
| 6 | `GET /versions` | Lists both versions with correct deprecation info |

## 8. Difficulty Level

🟡 Intermediate — the exercise is architectural (shared domain model +
thin version adapters, avoiding duplicated logic) more than any single
hard algorithm.

## 9. Concepts Practiced

`api-versioning`, `rest-fundamentals`, `api-validation`, `system-design`

## Stretch Goals (optional)

- Add a v3 with yet another shape to prove the adapter pattern scales
  without touching v1/v2.
- Add version selection via an `Accept` header instead of URL path, and
  compare tradeoffs.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
