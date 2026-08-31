# 0009 - Priority Job Queue

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a job queue service: clients submit jobs with a priority and
payload, workers poll for the next job to execute (highest priority
first, then oldest first), report success/failure, and failed jobs are
retried up to a limit before landing in a dead-letter state. This problem
is about building queue semantics (visibility timeout, safe concurrent
polling, dead-lettering) yourself, without a message broker — the
foundational concepts behind SQS/Sidekiq/BullMQ.

## 2. Functional Requirements

- [ ] Submit a job with a priority (integer, higher = more urgent) and an
      arbitrary JSON payload
- [ ] A worker polls for the next available job: highest priority first,
      ties broken by oldest `created_at` first
- [ ] Polling a job marks it `in_progress` and invisible to other workers
      for a visibility timeout window (e.g. 30s) — if the worker doesn't
      report back within that window, the job becomes available again
- [ ] Worker reports success → job marked `completed`
- [ ] Worker reports failure → job's `attempt_count` increments; if under
      the retry limit, it becomes available again (optionally with
      backoff); if the limit is exceeded, it becomes `dead`
- [ ] Get a job's current status
- [ ] List jobs filterable by status
- [ ] Two workers polling concurrently must never both receive the same
      job (this is the core correctness property of this problem)

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/jobs` | Submit a job | No |
| POST | `/jobs/poll` | Atomically claim the next available job | No |
| POST | `/jobs/{id}/complete` | Report a claimed job as succeeded | No |
| POST | `/jobs/{id}/fail` | Report a claimed job as failed | No |
| GET | `/jobs/{id}` | Get job status | No |
| GET | `/jobs` | List jobs (filterable by status, paginated) | No |

## 4. Request / Response Examples

### Submit a job

```http
POST /jobs
Content-Type: application/json

{ "priority": 5, "payload": { "task": "send_email", "to": "user@example.com" } }
```

`201 Created`:
```json
{
  "id": "job_1",
  "priority": 5,
  "payload": { "task": "send_email", "to": "user@example.com" },
  "status": "queued",
  "attempt_count": 0,
  "max_attempts": 3,
  "created_at": "2026-08-30T12:00:00Z"
}
```

### Poll for the next job

```http
POST /jobs/poll
Content-Type: application/json

{ "worker_id": "worker-a" }
```

`200 OK` (job claimed):
```json
{
  "id": "job_1",
  "status": "in_progress",
  "claimed_by": "worker-a",
  "visibility_expires_at": "2026-08-30T12:00:30Z",
  "payload": { "task": "send_email", "to": "user@example.com" }
}
```

`204 No Content` if no job is currently available.

### Report failure

```http
POST /jobs/job_1/fail
Content-Type: application/json

{ "worker_id": "worker-a", "error": "SMTP timeout" }
```

`200 OK`:
```json
{ "id": "job_1", "status": "queued", "attempt_count": 1 }
```
(or `"status": "dead"` if `attempt_count` reaches `max_attempts`.)

### Claim conflict (job already claimed by someone else / doesn't exist)

`409 Conflict`:
```json
{
  "error": {
    "code": "JOB_NOT_CLAIMABLE",
    "message": "Job job_1 is not claimed by worker-b or is not in_progress",
    "details": {}
  }
}
```

## 5. Constraints

- `priority`: integer, higher value = served first. Default 0 if omitted.
- Visibility timeout: 30s default (configurable). A job whose
  `visibility_expires_at` has passed and is still `in_progress` must be
  returned to `queued` automatically (checked lazily on poll, or via a
  background sweep — document your choice).
- `max_attempts`: default 3. Exceeding it moves the job to `dead`
  (terminal, not retried further; must be manually resubmitted as a new
  job if desired).
- `complete`/`fail` must verify the calling `worker_id` matches the
  current claim — a stale/wrong worker reporting on a job it doesn't hold
  gets 409, not silently accepted.
- **Concurrency correctness**: polling must use an atomic claim operation
  (e.g. a single `UPDATE ... WHERE status='queued' ... RETURNING`, or an
  in-memory lock) — never a read-then-write race that could hand the same
  job to two workers.

## 6. Suggested Database Schema

```sql
CREATE TABLE jobs (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    priority INTEGER NOT NULL DEFAULT 0,
    payload JSONB NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'queued',  -- queued|in_progress|completed|failed_retry|dead
    attempt_count INTEGER NOT NULL DEFAULT 0,
    max_attempts INTEGER NOT NULL DEFAULT 3,
    claimed_by VARCHAR(100),
    visibility_expires_at TIMESTAMPTZ,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE INDEX idx_jobs_poll ON jobs(status, priority DESC, created_at ASC);
```
The poll query is essentially:
```sql
UPDATE jobs SET status='in_progress', claimed_by=$1, visibility_expires_at=now()+interval '30 seconds'
WHERE id = (
    SELECT id FROM jobs
    WHERE status='queued' OR (status='in_progress' AND visibility_expires_at < now())
    ORDER BY priority DESC, created_at ASC
    LIMIT 1
    FOR UPDATE SKIP LOCKED
)
RETURNING *;
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Submit a job | 201, `status: "queued"` |
| 2 | Poll with jobs available | 200, highest-priority queued job returned and marked `in_progress` |
| 3 | Poll with no jobs available | 204 |
| 4 | Poll twice in a row (two different jobs queued) | Each poll returns a different job — no duplicate claims |
| 5 | Priority ordering | A priority-10 job submitted after a priority-1 job is polled first |
| 6 | Tie-break on priority | Two same-priority jobs are polled oldest-first |
| 7 | Complete a claimed job | 200, `status: "completed"` |
| 8 | Fail a job under the retry limit | 200, `status: "queued"`, `attempt_count` incremented, becomes pollable again |
| 9 | Fail a job at the retry limit | `status: "dead"`, no longer returned by poll |
| 10 | Complete/fail with wrong `worker_id` | 409 |
| 11 | Job whose visibility timeout expired without a report | Becomes pollable again by another worker |
| 12 | Concurrent polling by 2 simulated workers for 1 available job | Only one worker receives it; the other gets 204 |

## 8. Difficulty Level

🟠 Advanced — requires real concurrency-safe claim semantics, a
visibility-timeout state machine, and retry/dead-letter logic; test case
12 specifically demands the implementation be verified under concurrent
load, matching the Advanced rubric in `docs/difficulty-levels.md`.

## 9. Concepts Practiced

`background-jobs`, `database-integration`, `transactions`,
`error-handling`, `system-design` (queue semantics, concurrency safety)

## Stretch Goals (optional)

- Add `message-queues`: reimplement using a real broker (Redis
  `BRPOPLPUSH`/streams, or RabbitMQ) and compare tradeoffs vs the
  hand-rolled DB-based queue in the README.
- Add exponential backoff between retry attempts instead of immediate
  requeue.
- Add `observability`: queue depth and dead-letter count metrics.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
