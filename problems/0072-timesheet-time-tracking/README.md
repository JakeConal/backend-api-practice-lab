# 0072 - Timesheet & Time Tracking

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Track work time via clock-in/clock-out entries against projects, prevent
overlapping entries for the same user, compute weekly totals, and
support a submit/approve workflow for timesheets before payroll export.

## 2. Functional Requirements

- [ ] Clock in (start a time entry against a project)
- [ ] Clock out (ends the currently open entry)
- [ ] Prevent clocking in while an entry is already open for that user
- [ ] Manually add a past time entry (with overlap validation against existing entries)
- [ ] Get weekly total hours per project for a user
- [ ] Submit a week's entries for approval (locks them from further edits)
- [ ] Manager approves/rejects a submitted week

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/users/{id}/clock-in` | Start an entry |
| POST | `/users/{id}/clock-out` | End the open entry |
| POST | `/users/{id}/entries` | Add a manual past entry |
| GET | `/users/{id}/weekly-summary?week=` | Weekly totals by project |
| POST | `/users/{id}/timesheets/{week}/submit` | Submit for approval |
| POST | `/timesheets/{id}/approve` | Manager approves |
| POST | `/timesheets/{id}/reject` | Manager rejects (reopens for edits) |

## 4. Request / Response Examples

### Clock in while already clocked in
`409 Conflict`:
```json
{ "error": { "code": "ALREADY_CLOCKED_IN", "message": "An entry is already open since 09:15", "details": {} } }
```

## 5. Constraints

- A user can have at most one open (no `ended_at`) entry at a time.
- Manual entries validated against overlap the same way as 0044's shift logic.
- A submitted timesheet's entries become read-only until approved/rejected; rejection reopens them for edits.
- Weekly boundary: ISO week (Monday-Sunday), document explicitly.

## 6. Suggested Database Schema

```sql
CREATE TABLE time_entries (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), user_id VARCHAR(100) NOT NULL, project_id VARCHAR(100) NOT NULL, started_at TIMESTAMPTZ NOT NULL, ended_at TIMESTAMPTZ, locked BOOLEAN NOT NULL DEFAULT false);
CREATE TABLE timesheets (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), user_id VARCHAR(100) NOT NULL, week VARCHAR(10) NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'draft');
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Clock in then clock out | Entry has both timestamps, correct duration |
| 2 | Clock in while already open | 409 |
| 3 | Add a manual entry overlapping an existing one | 409 |
| 4 | Weekly summary | Correct totals grouped by project |
| 5 | Submit a week | Entries become locked, further edit attempts rejected |
| 6 | Manager approves | Timesheet status `approved` |
| 7 | Manager rejects | Status back to `draft`, entries editable again |

## 8. Difficulty Level

🟡 Intermediate — overlap validation (same family as 0044) plus a submit/approve workflow with edit locking.

## 9. Concepts Practiced

`crud`, `api-validation`, `error-handling`, `database-integration`

## Stretch Goals (optional)

- Add overtime calculation with configurable weekly thresholds.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
