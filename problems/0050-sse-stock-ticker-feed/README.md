# 0050 - SSE Stock Ticker Feed

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Stream live price updates to clients via **Server-Sent Events** (not
WebSockets — a one-way, HTTP-native push mechanism, simpler than WS for
server→client-only feeds). Clients subscribe to a set of ticker symbols
and receive an event stream of price changes as they happen.

## 2. Functional Requirements

- [ ] `GET` endpoint that upgrades to an SSE stream (`Content-Type:
      text/event-stream`), accepting a `symbols` query param
- [ ] A background price generator/updater publishes changes at random
      intervals for subscribed symbols
- [ ] Each SSE event has a named `event: price_update` and JSON `data`
      payload
- [ ] Periodic `event: heartbeat` events (e.g. every 15s) to keep
      connections alive through proxies
- [ ] Reconnection support via SSE's built-in `Last-Event-ID` header —
      resuming clients receive any events missed since that ID (bounded
      backlog, e.g. last 100 events per symbol)
- [ ] Plain REST endpoint to fetch the current snapshot price (for
      clients that don't want streaming)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/stream/prices?symbols=AAPL,GOOG` | SSE stream (text/event-stream) |
| GET | `/prices/{symbol}` | Current snapshot price (plain REST) |

## 4. Request / Response Examples

### SSE stream (illustrative wire format)
```
event: price_update
id: 42
data: {"symbol":"AAPL","price":193.21,"ts":"2026-08-30T12:00:00Z"}

event: heartbeat
data: {}
```

## 5. Constraints

- Reconnect with `Last-Event-ID: 41` replays events 42+ for that
  connection's subscribed symbols, from the bounded in-memory backlog
  only (not unlimited history).
- Heartbeat interval: 15s.
- `symbols` param required and validated against a known symbol list; unknown symbols → 400.

## 6. Suggested Database Schema

Not required — in-memory current prices + a small ring buffer of recent
events per symbol is sufficient; no persistence needed for this problem.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Connect to stream for a known symbol | Receives `price_update` events over time |
| 2 | Connect with an unknown symbol | 400 |
| 3 | Snapshot endpoint for a symbol | Returns current price synchronously |
| 4 | Idle connection past heartbeat interval | Receives `heartbeat` events, connection stays open |
| 5 | Reconnect with `Last-Event-ID` | Receives only events after that id, no duplicates, no gaps within backlog window |
| 6 | Reconnect with a `Last-Event-ID` older than the backlog window | Receives all currently buffered events (documented graceful degradation, not an error) |

## 8. Difficulty Level

🟡 Intermediate — SSE protocol mechanics (event framing, IDs, resumption) are the core learning target, distinct from full-duplex WebSockets used elsewhere in this repo.

## 9. Concepts Practiced

`websockets` (real-time push family), `background-jobs`, `system-design`

## Stretch Goals (optional)

- Add per-connection backpressure handling if a slow client can't keep up with the update rate.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
