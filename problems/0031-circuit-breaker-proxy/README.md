# 0031 - Circuit Breaker Proxy

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a small proxy service that sits in front of an unreliable upstream:
it implements the Circuit Breaker pattern (closed → open → half-open)
so that once an upstream starts failing repeatedly, the proxy stops
calling it for a cool-down period and fails fast instead — protecting
both itself and the struggling upstream from pile-up. Stand up a
deliberately flaky mock upstream to test against.

## 2. Functional Requirements

- [ ] Stand up a mock upstream service with an endpoint you can toggle
      between healthy and failing (for testing)
- [ ] `POST /proxy/call` forwards to the upstream and returns its response
- [ ] Track consecutive failures; after N consecutive failures, the
      circuit **opens**: subsequent calls fail immediately (without
      actually hitting the upstream) with a clear "circuit open" error
- [ ] After a cool-down period, the circuit moves to **half-open**: the
      next single call is allowed through as a test
- [ ] If that test call succeeds, the circuit **closes** (normal
      operation resumes); if it fails, the circuit **re-opens** and the
      cool-down restarts
- [ ] `GET /proxy/status` exposes the current circuit state for
      observability/testing

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/proxy/call` | Forward a call to the upstream through the circuit breaker |
| GET | `/proxy/status` | Get current circuit state |
| POST | `/upstream/toggle` | (mock upstream) flip healthy/failing for testing |

## 4. Request / Response Examples

### Normal call (circuit closed)

`200 OK`: upstream's response passed through.

### Circuit open (fails fast)

`503 Service Unavailable`:
```json
{ "error": { "code": "CIRCUIT_OPEN", "message": "Upstream circuit is open; not attempting call", "details": { "retry_after": 18 } } }
```

### Status

```json
{ "state": "open", "consecutive_failures": 5, "opened_at": "2026-08-30T12:00:00Z", "cooldown_remaining_seconds": 18 }
```

## 5. Constraints

- Failure threshold: e.g. 5 consecutive failures opens the circuit
  (configurable).
- Cool-down: e.g. 30 seconds before allowing a half-open test call
  (configurable).
- While open, calls must not attempt the upstream at all — verify via a
  call counter on the mock upstream that it receives zero calls while
  open.
- Only one test call is allowed through during half-open at a time — a
  second concurrent request while half-open should also fail fast rather
  than both being let through as tests.

## 6. Suggested Database Schema

No persistent schema required — circuit state is runtime state (in-memory
struct/atomic), though you may persist for observability if desired.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Upstream healthy, call proxy | 200, passed through |
| 2 | Toggle upstream failing, call 5 times | First few return upstream's failure; after threshold, state becomes `open` |
| 3 | Call while circuit is open | 503 `CIRCUIT_OPEN`, upstream receives no call (verified via call counter) |
| 4 | Wait past cool-down, call once | Half-open test call attempted (reaches upstream) |
| 5 | Half-open test call succeeds (toggle upstream healthy first) | Circuit closes, normal operation resumes |
| 6 | Half-open test call fails | Circuit re-opens, cool-down restarts |
| 7 | `GET /proxy/status` reflects state changes accurately | Verified across all above transitions |

## 8. Difficulty Level

🟠 Advanced — a genuine state machine with time-based transitions and
concurrency-sensitive half-open handling, applied to real inter-service
calls.

## 9. Concepts Practiced

`microservices-communication`, `error-handling`, `system-design`
(resilience patterns), `observability`

## Stretch Goals (optional)

- Add per-upstream circuit breakers if proxying to multiple services.
- Expose breaker state transition history/logs.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
