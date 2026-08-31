# 0053 - Task DAG Scheduler

> Difficulty: 🔴 Expert

## 1. Problem Description

Schedule tasks with dependencies expressed as a DAG (directed acyclic
graph): a task only becomes runnable once all its dependencies have
completed. The scheduler must detect cycles at submission time, compute
a valid execution order (topological sort), and run independent tasks
concurrently while respecting dependency order.

## 2. Functional Requirements

- [ ] Submit a workflow: a set of tasks with named dependencies between them
- [ ] Reject a workflow containing a dependency cycle at submission (topological validation before any execution starts)
- [ ] Execute the workflow: tasks with no unmet dependencies become
      runnable immediately; a background worker pool executes runnable
      tasks (simulate task work with a short async operation)
- [ ] A task only starts once ALL its dependencies have completed successfully
- [ ] If a task fails, all tasks depending on it (transitively) are marked `skipped`, not run
- [ ] Get workflow status: overall + per-task status (pending/running/completed/failed/skipped)
- [ ] Get the computed execution order (topological sort) for a workflow, independent of actual runtime

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/workflows` | Submit a workflow (rejects cycles) |
| POST | `/workflows/{id}/execute` | Start execution |
| GET | `/workflows/{id}` | Overall + per-task status |
| GET | `/workflows/{id}/execution-order` | Topological order |

## 4. Request / Response Examples

### Submit with a cycle
```json
{ "tasks": [{ "id": "a", "depends_on": ["b"] }, { "id": "b", "depends_on": ["a"] }] }
```
`400 Bad Request`:
```json
{ "error": { "code": "CYCLE_DETECTED", "message": "Dependency cycle involving tasks: a, b", "details": { "cycle": ["a", "b", "a"] } } }
```

### Status during execution
```json
{ "workflow_id": "w1", "status": "running", "tasks": [{ "id": "a", "status": "completed" }, { "id": "b", "status": "running" }, { "id": "c", "status": "pending" }] }
```

## 5. Constraints

- Cycle detection via DFS (or Kahn's algorithm) at submission — no partial execution of an invalid graph.
- A task's dependencies must all be `completed` before it transitions to `runnable`.
- A failed task cascades `skipped` status to all transitive dependents, computed once, not re-evaluated per task individually in a way that could race.
- Independent tasks (no dependency relationship) may run concurrently — the scheduler is not purely sequential.

## 6. Suggested Database Schema

```sql
CREATE TABLE workflows (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), status VARCHAR(20) NOT NULL DEFAULT 'pending');
CREATE TABLE workflow_tasks (workflow_id UUID NOT NULL REFERENCES workflows(id), task_id VARCHAR(100) NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'pending', PRIMARY KEY (workflow_id, task_id));
CREATE TABLE task_dependencies (workflow_id UUID NOT NULL, task_id VARCHAR(100) NOT NULL, depends_on_task_id VARCHAR(100) NOT NULL);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Submit a valid DAG | 201 |
| 2 | Submit a workflow with a 2-node cycle | 400, `CYCLE_DETECTED` |
| 3 | Submit a workflow with a longer indirect cycle (a→b→c→a) | 400, cycle detected |
| 4 | Execute a linear chain (a→b→c) | Tasks run strictly in order |
| 5 | Execute a diamond (a→b, a→c, b→d, c→d) | b and c run concurrently after a; d waits for both |
| 6 | A task fails mid-execution | All transitive dependents marked `skipped`, not run |
| 7 | Get execution order for a valid DAG | Matches a valid topological ordering (there may be multiple valid orders — verify validity, not exact match) |

## 8. Difficulty Level

🔴 Expert — graph algorithms (cycle detection, topological sort) combined with real concurrent execution and failure propagation.

## 9. Concepts Practiced

`system-design`, `background-jobs`, `concurrency`, `error-handling`

## Stretch Goals (optional)

- Support retries with backoff for individually failed tasks before cascading skip.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
