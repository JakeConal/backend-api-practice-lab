# 0063 - SSE Live Operations Dashboard

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Stream live aggregated operational metrics (requests/sec, error rate,
active users) to a dashboard client via SSE, computed server-side from
an internal event stream — distinct from 0050 (which streams raw
per-symbol price ticks): here the server aggregates raw events into
rolling-window metrics before ever pushing to clients.

## 2. Functional Requirements

- [ ] Internal endpoint to record raw events (request completed, error occurred, user activity)
- [ ] Background aggregator computes rolling 10-second-window metrics from raw events
- [ ] SSE stream pushes the latest computed metrics snapshot every time the window rolls (not on every raw event — pre-aggregated, throttled)
- [ ] Get current snapshot via plain REST (for clients that poll instead of stream)
- [ ] Multiple concurrent SSE subscribers all receive the same broadcast snapshots (fan-out, not one aggregator per subscriber)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/events` | Record a raw event (internal use) |
| GET | `/stream/dashboard` | SSE stream of aggregated snapshots |
| GET | `/dashboard/snapshot` | Current snapshot (plain REST) |

## 4. Request / Response Examples

### Snapshot
```json
{ "window_start": "2026-08-30T12:00:00Z", "requests_per_sec": 142.3, "error_rate": 0.012, "active_users": 88 }
```

## 5. Constraints

- Aggregation window: 10 seconds, non-overlapping (tumbling window).
- SSE pushes exactly one event per window roll, not per raw event — verify by counting SSE events vs raw events over a test period.
- All subscribers connected during the same window receive an identical snapshot payload (single aggregation computed once, fanned out to N connections).

## 6. Suggested Database Schema

Not required — in-memory rolling counters are sufficient; no persistence needed for this problem.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Record several events within one window | Aggregated correctly into the next snapshot |
| 2 | Connect to the SSE stream | Receives one snapshot per window roll |
| 3 | Two concurrent SSE subscribers | Both receive identical snapshot payloads at the same time |
| 4 | Snapshot REST endpoint | Matches the most recently computed window |
| 5 | No events in a window | Snapshot still emitted with zero-valued metrics, not skipped |
| 6 | High event volume within one window | Metrics still correctly aggregated (no dropped counts under load) |

## 8. Difficulty Level

🟡 Intermediate — tumbling-window aggregation plus fan-out broadcast to multiple SSE subscribers.

## 9. Concepts Practiced

`background-jobs`, `observability`, `system-design`

## Stretch Goals (optional)

- Add sliding (overlapping) window mode as an alternative to tumbling, selectable by the client.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
