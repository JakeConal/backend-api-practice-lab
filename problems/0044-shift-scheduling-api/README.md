# 0044 - Shift Scheduling API

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Schedule employee shifts with overlap prevention: an employee cannot be
assigned two overlapping shifts, and a shift cannot be double-booked to
the same slot. Practices interval-overlap validation logic.

## 2. Functional Requirements

- [ ] Create a shift: employee, start time, end time, role
- [ ] Reject a shift that overlaps an existing shift for the same employee
- [ ] List an employee's shifts within a date range
- [ ] List all shifts for a given day (roster view)
- [ ] Update a shift's time (re-validated against overlap)
- [ ] Delete/cancel a shift
- [ ] Swap two employees' shifts atomically (both succeed or neither does)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/shifts` | Create a shift |
| GET | `/employees/{id}/shifts?from=&to=` | Employee's shifts in range |
| GET | `/shifts?date=` | Roster for a day |
| PATCH | `/shifts/{id}` | Update time |
| DELETE | `/shifts/{id}` | Cancel |
| POST | `/shifts/swap` | Atomically swap two shifts' employees |

## 4. Request / Response Examples

### Overlap rejected
`409 Conflict`:
```json
{ "error": { "code": "SHIFT_OVERLAP", "message": "Employee already has a shift from 09:00 to 13:00 overlapping this request", "details": {} } }
```

## 5. Constraints

- Overlap check: `new.start < existing.end AND new.end > existing.start`.
- `start < end` required, else 400.
- Swap must be atomic — a failure on either side rolls back both.

## 6. Suggested Database Schema

```sql
CREATE TABLE shifts (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), employee_id VARCHAR(100) NOT NULL, role VARCHAR(50), starts_at TIMESTAMPTZ NOT NULL, ends_at TIMESTAMPTZ NOT NULL, CHECK (starts_at < ends_at));
CREATE INDEX idx_shifts_employee_time ON shifts(employee_id, starts_at, ends_at);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a non-overlapping shift | 201 |
| 2 | Create an overlapping shift for the same employee | 409 |
| 3 | Create an overlapping-time shift for a different employee | 201 (no cross-employee conflict) |
| 4 | Adjacent shifts (end == next start) | 201, not treated as overlapping |
| 5 | `start >= end` | 400 |
| 6 | Update a shift into overlap with another of theirs | 409 |
| 7 | Roster for a day | Includes all employees' shifts on that day |
| 8 | Swap two shifts | Both employees exchanged atomically; a failure on one side leaves neither changed |

## 8. Difficulty Level

🟡 Intermediate — interval-overlap logic plus atomic multi-row updates for swap.

## 9. Concepts Practiced

`crud`, `api-validation`, `transactions`, `database-integration`

## Stretch Goals (optional)

- Add role-based minimum-staffing validation per shift slot.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
