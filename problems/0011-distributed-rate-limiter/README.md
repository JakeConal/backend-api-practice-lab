# 0011 - Distributed Rate Limiter Service

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a standalone rate-limiting service: clients ask "may `key X` perform
an action right now?" and the service answers allow/deny based on a
configurable limit, using an algorithm that stays correct under multiple
service instances sharing one backing store (Redis). This is the
rate-limiter-as-a-microservice pattern used to gate other services,
rather than rate-limiting bolted onto a single app's own endpoints (as in
problem 0005).

## 2. Functional Requirements

- [ ] Register a rate limit policy: `key_pattern`, `limit`, `window_seconds`
- [ ] `POST /check` — given a `key` and `policy_id`, atomically consume one
      unit and return allow/deny + remaining quota + reset time
- [ ] Implement the algorithm using a **sliding window log** or
      **token bucket** (pick one, document your choice and why) —
      correctness must hold even if multiple instances of your service
      check the same key concurrently
- [ ] `GET /status` — inspect a key's current usage without consuming quota
- [ ] Support per-key overrides (e.g. an allow-listed key gets a higher
      limit than the policy default)
- [ ] Return `429`-shaped semantics (allowed=false + retry_after) rather
      than actually returning an HTTP 429 itself, since this service is
      meant to be *called by* other services deciding what to do

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/policies` | Register a rate limit policy | No |
| GET | `/policies/{id}` | Get a policy | No |
| POST | `/check` | Atomically check + consume quota for a key | No |
| GET | `/status` | Inspect a key's usage without consuming | No |
| PUT | `/overrides/{key}` | Set a per-key override limit | No |

## 4. Request / Response Examples

### Register a policy

```http
POST /policies
Content-Type: application/json

{ "name": "api-writes", "limit": 100, "window_seconds": 60 }
```

`201 Created`:
```json
{ "id": "pol_1", "name": "api-writes", "limit": 100, "window_seconds": 60 }
```

### Check + consume

```http
POST /check
Content-Type: application/json

{ "policy_id": "pol_1", "key": "user:42" }
```

`200 OK` (allowed):
```json
{ "allowed": true, "remaining": 87, "limit": 100, "reset_at": "2026-08-30T12:01:00Z" }
```

`200 OK` (denied — still 200, since the caller decides what to do):
```json
{ "allowed": false, "remaining": 0, "limit": 100, "reset_at": "2026-08-30T12:01:00Z", "retry_after": 12 }
```

## 5. Constraints

- `limit` and `window_seconds`: both positive integers.
- Algorithm must be atomic per check (no read-then-write race that lets
  two concurrent checks both succeed when only one unit of quota remains)
  — use Redis `INCR`+`EXPIRE`/Lua script, or an equivalent atomic
  primitive if not using Redis.
- Per-key overrides take priority over the policy default when present.
- `/status` must never consume quota, even under concurrent calls with
  `/check`.

## 6. Suggested Database Schema

```sql
CREATE TABLE policies (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    name VARCHAR(100) UNIQUE NOT NULL,
    limit_count INTEGER NOT NULL CHECK (limit_count > 0),
    window_seconds INTEGER NOT NULL CHECK (window_seconds > 0)
);

CREATE TABLE key_overrides (
    key VARCHAR(200) PRIMARY KEY,
    policy_id UUID NOT NULL REFERENCES policies(id),
    limit_count INTEGER NOT NULL CHECK (limit_count > 0)
);
```
Live counters belong in Redis (sorted sets for sliding-window-log, or a
counter+TTL for fixed/token-bucket), not the relational store above.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Register a policy | 201 |
| 2 | Check under the limit | `allowed: true`, `remaining` decrements |
| 3 | Check exactly at the limit boundary | The Nth check (N=limit) still allowed; N+1th denied |
| 4 | Check after the window has elapsed | Quota resets, `allowed: true` again |
| 5 | Concurrent checks racing near the limit boundary | Exactly `limit` checks succeed, never more |
| 6 | Per-key override set higher than policy default | That key's `remaining`/`limit` reflect the override, not the policy |
| 7 | `/status` for a key with no checks yet | Full quota reported, no consumption |
| 8 | `/status` does not decrement `remaining` on repeated calls | Confirmed via two consecutive `/status` calls returning identical `remaining` |
| 9 | Check with unknown `policy_id` | 404 |

## 8. Difficulty Level

🟠 Advanced — requires an atomic, concurrency-correct counting algorithm
backed by a shared store, with explicit reasoning about correctness under
multi-instance access — matches the Advanced rubric in
`docs/difficulty-levels.md`.

## 9. Concepts Practiced

`rate-limiting`, `system-design`, `caching`, `api-validation`,
`error-handling`

## Stretch Goals (optional)

- Implement both sliding-window-log and token-bucket as swappable
  strategies and load-test to compare burst behavior.
- Add `observability`: expose per-policy allow/deny counters.
- Add `microservices-communication`: have a second toy service call this
  one before processing its own requests, demonstrating the
  rate-limiter-as-a-microservice pattern end-to-end.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
