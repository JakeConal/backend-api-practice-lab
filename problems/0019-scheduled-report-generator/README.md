# 0019 - Scheduled Report Generator

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a service that generates reports (e.g. "sales summary CSV") on two
paths: on-demand (client requests a report right now, polls for
completion) and on a recurring schedule (e.g. "every day at 9am, generate
yesterday's summary automatically"). This problem is about scheduled/cron
background work plus a long-running-job status pattern — different from
problem 0009's queue (which is about worker claim semantics) and problem
0007's webhooks (which is about outbound delivery).

## 2. Functional Requirements

- [ ] Request an on-demand report: `POST /reports` with a `type` and date
      range, returns immediately with a `pending` report record
- [ ] Report generation happens asynchronously (background worker), not
      inline in the request
- [ ] Poll a report's status: `pending → processing → completed` (or
      `failed`), with a `download_url` once completed
- [ ] Download the generated report file once ready
- [ ] Create a recurring schedule: "generate report type X every day at
      HH:MM" — the service triggers generation automatically at that time
      without a client request
- [ ] List past runs of a schedule (each run produces its own report
      record, linked back to the schedule)
- [ ] Pause/resume a schedule

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/reports` | Request an on-demand report | No |
| GET | `/reports/{id}` | Get report status | No |
| GET | `/reports/{id}/download` | Download the completed report file | No |
| POST | `/schedules` | Create a recurring schedule | No |
| GET | `/schedules/{id}` | Get a schedule's config | No |
| POST | `/schedules/{id}/pause` | Pause a schedule | No |
| POST | `/schedules/{id}/resume` | Resume a paused schedule | No |
| GET | `/schedules/{id}/runs` | List past runs (report records) for a schedule | No |

## 4. Request / Response Examples

### Request an on-demand report

```http
POST /reports
Content-Type: application/json

{ "type": "sales_summary", "start_date": "2026-08-01", "end_date": "2026-08-31" }
```

`202 Accepted`:
```json
{
  "id": "rpt_1",
  "type": "sales_summary",
  "status": "pending",
  "start_date": "2026-08-01",
  "end_date": "2026-08-31",
  "created_at": "2026-08-30T12:00:00Z"
}
```

### Poll status

```http
GET /reports/rpt_1
```

`200 OK`:
```json
{
  "id": "rpt_1",
  "status": "completed",
  "download_url": "/reports/rpt_1/download",
  "completed_at": "2026-08-30T12:00:05Z"
}
```

### Create a schedule

```http
POST /schedules
Content-Type: application/json

{ "type": "sales_summary", "cron": "0 9 * * *", "timezone": "UTC" }
```

`201 Created`:
```json
{ "id": "sch_1", "type": "sales_summary", "cron": "0 9 * * *", "timezone": "UTC", "paused": false }
```

## 5. Constraints

- `type`: from a small fixed enum (e.g. `sales_summary`, `user_activity`)
  — reject unknown types with 400.
- `start_date`/`end_date`: `start_date <= end_date`, otherwise 400.
- `cron`: valid 5-field cron expression, validated on creation (invalid
  expression → 400).
- Report generation is simulated work (e.g. write a CSV from seeded/fake
  data, with an artificial small delay) — the point is the async
  pending→processing→completed lifecycle and scheduling mechanism, not
  real business reporting logic.
- A schedule's triggered runs create real `report` records identical in
  shape to on-demand ones, linked via a `schedule_id` field, so both paths
  share the same status/download mechanics.

## 6. Suggested Database Schema

```sql
CREATE TABLE reports (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    schedule_id UUID REFERENCES schedules(id),  -- null for on-demand reports
    type VARCHAR(50) NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'pending', -- pending|processing|completed|failed
    start_date DATE,
    end_date DATE,
    file_path TEXT,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    completed_at TIMESTAMPTZ
);

CREATE TABLE schedules (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    type VARCHAR(50) NOT NULL,
    cron VARCHAR(50) NOT NULL,
    timezone VARCHAR(50) NOT NULL DEFAULT 'UTC',
    paused BOOLEAN NOT NULL DEFAULT false,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Request an on-demand report | 202, `status: "pending"` |
| 2 | Poll shortly after | `status` progresses to `processing` then `completed` (verify eventually, e.g. via a short poll loop in the test) |
| 3 | Download a completed report | 200, correct file content type |
| 4 | Download a report still pending/processing | 409 (not ready yet) |
| 5 | Request with `start_date > end_date` | 400 |
| 6 | Request with unknown `type` | 400 |
| 7 | Create schedule with invalid cron expression | 400 |
| 8 | Create a valid schedule | 201, `paused: false` |
| 9 | Pause a schedule | Subsequent scheduled trigger time does not produce a new run while paused |
| 10 | Resume a paused schedule | Triggers resume producing runs again |
| 11 | List runs for a schedule after it has fired at least once (simulate/fast-forward the trigger in tests rather than waiting real time) | Contains the resulting report record(s), each with `schedule_id` set |

## 8. Difficulty Level

🟡 Intermediate — async job lifecycle plus cron-based scheduling is more
involved than plain CRUD, but doesn't require distributed coordination
(single-instance scheduling is acceptable for this problem).

## 9. Concepts Practiced

`background-jobs`, `api-validation`, `error-handling`,
`database-integration`, `file-upload` (file serving, the download side)

## Stretch Goals (optional)

- Move report generation onto the priority job queue from problem 0009
  instead of an ad-hoc worker.
- Add `observability`: track average generation time per report type.
- Support multiple output formats (CSV vs JSON) via a query param.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
