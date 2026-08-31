# 0037 - Service Health Aggregator

> Difficulty: 🟢 Beginner

## 1. Problem Description

Build a health-check aggregator: register a set of downstream services
(each with its own `/health` URL), the aggregator polls them
periodically in the background, and exposes a combined status endpoint
showing each service's current health plus an overall system status. A
good beginner-friendly introduction to background polling and simple
service registration.

## 2. Functional Requirements

- [ ] Register a service to monitor (`name` + `health_url`)
- [ ] A background poller checks each registered service's health URL on
      an interval (e.g. every 10s), recording status + latency + last
      checked time
- [ ] `GET /health/summary` returns every registered service's last-known
      status plus an overall `healthy`/`degraded`/`down` aggregate
      (`down` if any critical service is down; `degraded` if any
      non-critical service is down; document your exact rule)
- [ ] `GET /services/{id}/history` returns recent check results for one
      service (paginated)
- [ ] Mark a service as `critical` or not at registration time (affects
      the aggregate rule above)
- [ ] Deregister a service

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/services` | Register a service to monitor |
| DELETE | `/services/{id}` | Deregister |
| GET | `/health/summary` | Aggregate health view |
| GET | `/services/{id}/history` | Recent check history (paginated) |

## 4. Request / Response Examples

### Register

`201 Created`:
```json
{ "id": "svc_1", "name": "orders-service", "health_url": "http://localhost:9001/health", "critical": true }
```

### Summary

```json
{
  "overall": "degraded",
  "services": [
    { "id": "svc_1", "name": "orders-service", "status": "up", "latency_ms": 12, "last_checked_at": "2026-08-30T12:00:10Z" },
    { "id": "svc_2", "name": "recommendations-service", "status": "down", "latency_ms": null, "last_checked_at": "2026-08-30T12:00:10Z" }
  ]
}
```

## 5. Constraints

- Poll interval: e.g. 10s (configurable).
- A service is `down` if the health URL times out (e.g. 3s) or returns
  non-2xx.
- Overall aggregate: `down` if any `critical: true` service is `down`;
  `degraded` if any non-critical service is `down` (with all criticals
  up); `healthy` otherwise — document if you choose a different rule.

## 6. Suggested Database Schema

```sql
CREATE TABLE monitored_services (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, health_url TEXT NOT NULL, critical BOOLEAN NOT NULL DEFAULT false);
CREATE TABLE health_checks (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(), service_id UUID NOT NULL REFERENCES monitored_services(id),
    status VARCHAR(10) NOT NULL, latency_ms INTEGER, checked_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Register a service | 201 |
| 2 | Poller runs against a healthy mock service | History shows `status: "up"` entries accumulating |
| 3 | Mock service goes down | Next poll records `status: "down"`; summary reflects it |
| 4 | Critical service down | Overall `"down"` |
| 5 | Only non-critical service down | Overall `"degraded"` |
| 6 | All services up | Overall `"healthy"` |
| 7 | Deregister a service | No longer appears in summary or future polls |
| 8 | History pagination | Correct paginated slices, newest first |

## 8. Difficulty Level

🟢 Beginner — simple background polling loop and an aggregation rule;
good first exposure to background jobs before harder queue/retry problems.

## 9. Concepts Practiced

`background-jobs`, `observability`, `microservices-communication`,
`api-validation`

## Stretch Goals (optional)

- Add alerting (webhook, reuse 0007) when overall status changes.
- Add configurable per-service poll intervals and timeout thresholds.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
