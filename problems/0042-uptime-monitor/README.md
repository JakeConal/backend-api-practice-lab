# 0042 - Uptime Monitor

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Monitor external URLs on an interval, record up/down history, compute
uptime percentage over a window, and trigger an alert (webhook, reusing
0007's pattern conceptually) when status changes. Distinct from 0037
(which aggregates your *own* microservices) — this monitors arbitrary
external endpoints for end users, like a mini Pingdom/UptimeRobot.

## 2. Functional Requirements

- [ ] Register a monitor: URL, check interval, expected status code
- [ ] Background poller checks each monitor on its interval
- [ ] Record each check result (status, latency, timestamp)
- [ ] Get a monitor's current status + uptime % over a window (24h/7d/30d)
- [ ] Get check history (paginated)
- [ ] Configure an alert webhook URL fired on status transition (up→down or down→up)
- [ ] Pause/resume a monitor

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/monitors` | Register a monitor |
| GET | `/monitors/{id}` | Current status + uptime % |
| GET | `/monitors/{id}/checks` | Check history (paginated) |
| POST | `/monitors/{id}/pause` | Pause |
| POST | `/monitors/{id}/resume` | Resume |

## 4. Request / Response Examples

### Register
```json
{ "id": "mon_1", "url": "https://example.com", "interval_seconds": 60, "expected_status": 200, "alert_webhook_url": "https://hooks.example.com/x" }
```

### Status
```json
{ "id": "mon_1", "current_status": "up", "uptime_pct_24h": 99.8, "last_checked_at": "2026-08-30T12:00:00Z" }
```

## 5. Constraints

- `interval_seconds`: minimum 30s to avoid hammering targets.
- Timeout per check: 10s; timeout counts as `down`.
- Alert fires only on transition (up→down / down→up), not on every check.
- Uptime % computed from stored checks over the requested window, not a running counter that could drift.

## 6. Suggested Database Schema

```sql
CREATE TABLE monitors (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), url TEXT NOT NULL, interval_seconds INTEGER NOT NULL, expected_status INTEGER NOT NULL, alert_webhook_url TEXT, paused BOOLEAN NOT NULL DEFAULT false);
CREATE TABLE monitor_checks (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), monitor_id UUID NOT NULL REFERENCES monitors(id), status VARCHAR(10) NOT NULL, latency_ms INTEGER, checked_at TIMESTAMPTZ NOT NULL DEFAULT now());
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Register a monitor | 201 |
| 2 | Poller checks a healthy mock target | History accumulates `up` results |
| 3 | Target goes down | Status transitions, webhook fires exactly once |
| 4 | Target stays down across multiple checks | Webhook does not re-fire on every check, only the transition |
| 5 | Target recovers | Transition webhook fires again (down→up) |
| 6 | Uptime % calculation | Matches manual calculation from stored checks |
| 7 | Pause a monitor | No further checks recorded until resumed |

## 8. Difficulty Level

🟡 Intermediate — background polling with transition-only alerting and windowed aggregation.

## 9. Concepts Practiced

`background-jobs`, `observability`, `database-integration`, `microservices-communication`

## Stretch Goals (optional)

- Multi-region checking (simulate checks from different "regions").

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
