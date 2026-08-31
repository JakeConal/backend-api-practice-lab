# 0065 - Cron-Style Recurring Job Scheduler

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Schedule recurring background jobs using cron expressions, track each
run's execution history, and prevent overlapping runs of the same job
(if a run is still in progress when the next trigger time arrives,
either skip or queue it — configurable per job). Distinct from 0053
(dependency-graph one-shot workflows) and 0019 (report-specific
scheduling) — this is a generic recurring-job scheduler with cron parsing.

## 2. Functional Requirements

- [ ] Register a job: name, cron expression, overlap policy (`skip` or `queue`)
- [ ] Background scheduler evaluates cron expressions and triggers due jobs
- [ ] Record each run: start time, end time, status (success/failure), output/error
- [ ] Enforce overlap policy: `skip` drops a trigger if the previous run
      is still active; `queue` runs immediately after the previous
      finishes (never runs concurrently with itself either way)
- [ ] Pause/resume a job (paused jobs are never triggered)
- [ ] Manually trigger a job run immediately (bypassing the schedule)
- [ ] Get a job's next scheduled run time and recent run history

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/jobs` | Register a job |
| POST | `/jobs/{id}/pause` | Pause |
| POST | `/jobs/{id}/resume` | Resume |
| POST | `/jobs/{id}/trigger` | Manual trigger |
| GET | `/jobs/{id}` | Job details + next run time |
| GET | `/jobs/{id}/runs` | Run history (paginated) |

## 4. Request / Response Examples

### Register
```json
{ "name": "nightly-cleanup", "cron": "0 2 * * *", "overlap_policy": "skip" }
```

### Run history entry
```json
{ "id": "run_1", "started_at": "2026-08-30T02:00:00Z", "ended_at": "2026-08-30T02:00:42Z", "status": "success" }
```

## 5. Constraints

- Standard 5-field cron syntax (`minute hour day month weekday`); invalid expressions rejected at registration with a specific parse error.
- `skip` policy: a trigger arriving while the previous run is still
  active is dropped and logged as `skipped` in run history (not silently ignored).
- `queue` policy: at most one queued run waits; a second trigger while
  one is already queued+running is itself skipped (bounded queue depth of 1).
- Paused jobs: scheduler never evaluates their cron expression until resumed.

## 6. Suggested Database Schema

```sql
CREATE TABLE jobs (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, cron_expr VARCHAR(50) NOT NULL, overlap_policy VARCHAR(10) NOT NULL DEFAULT 'skip', paused BOOLEAN NOT NULL DEFAULT false);
CREATE TABLE job_runs (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), job_id UUID NOT NULL REFERENCES jobs(id), started_at TIMESTAMPTZ NOT NULL, ended_at TIMESTAMPTZ, status VARCHAR(20) NOT NULL DEFAULT 'running');
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Register with a valid cron expression | 201 |
| 2 | Register with an invalid cron expression | 400 |
| 3 | Job triggers on schedule (simulate time) | New run recorded |
| 4 | Trigger arrives while previous run still active, `skip` policy | New trigger recorded as `skipped`, previous run unaffected |
| 5 | Trigger arrives while previous run still active, `queue` policy | Runs sequentially after previous completes, never concurrently |
| 6 | Pause a job | No runs triggered while paused |
| 7 | Manual trigger | Runs immediately regardless of schedule/pause state (document if pause blocks manual trigger too) |

## 8. Difficulty Level

🟡 Intermediate — cron expression evaluation plus overlap-safe execution semantics.

## 9. Concepts Practiced

`background-jobs`, `system-design`, `error-handling`

## Stretch Goals (optional)

- Add job execution timeout with forced termination and failure recording.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
