# 0074 - Weather Caching Proxy

> Difficulty: 🟢 Beginner

## 1. Problem Description

A proxy in front of an external weather API (simulate the upstream):
cache responses per location for a short TTL to reduce upstream calls
and cost, gracefully degrade to stale cached data if the upstream is
down, and expose cache hit/miss info for observability.

## 2. Functional Requirements

- [ ] Get current weather for a location (lat/lng or city name)
- [ ] Cache responses per location key for a TTL (e.g. 10 min)
- [ ] On cache miss, call the (simulated) upstream; on upstream failure,
      serve stale cache if available rather than erroring, flagged as stale
- [ ] If upstream fails AND no cache exists at all, return a 503 with a clear error
- [ ] Expose cache stats: hit count, miss count, current cache size

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/weather?location=` | Get current weather (cached) |
| GET | `/cache/stats` | Hit/miss/size stats |

## 4. Request / Response Examples

### Fresh cache hit
```json
{ "location": "London", "temp_c": 18.2, "conditions": "cloudy", "source": "cache", "stale": false }
```

### Upstream down, serving stale
```json
{ "location": "London", "temp_c": 17.5, "conditions": "cloudy", "source": "cache", "stale": true }
```

### Upstream down, no cache at all
`503 Service Unavailable`:
```json
{ "error": { "code": "UPSTREAM_UNAVAILABLE", "message": "Weather service is temporarily unavailable and no cached data exists", "details": {} } }
```

## 5. Constraints

- Cache TTL: 10 minutes fresh; stale data still served on upstream failure regardless of age (documented graceful-degradation behavior, not silently returned as fresh).
- `source` field always indicates `cache` or `upstream` so callers can distinguish.
- Cache stats reset only on process restart (in-memory), no persistence required.

## 6. Suggested Database Schema

Not required — in-memory TTL cache is sufficient.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | First request for a location | Cache miss, calls upstream, `source: upstream` |
| 2 | Immediate repeat request | Cache hit, `source: cache`, `stale: false` |
| 3 | Simulated upstream failure with fresh cache present | Still served from cache (no error), `stale` reflects actual cache age |
| 4 | Simulated upstream failure with only stale cache present | Served with `stale: true` |
| 5 | Simulated upstream failure with no cache at all | 503 |
| 6 | Cache stats after several hits/misses | Counters match actual request pattern |

## 8. Difficulty Level

🟢 Beginner — cache-aside pattern with graceful degradation, foundational caching exercise.

## 9. Concepts Practiced

`caching`, `error-handling`, `observability`, `microservices-communication`

## Stretch Goals (optional)

- Add per-location cache TTL override and a manual cache-bust endpoint.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
