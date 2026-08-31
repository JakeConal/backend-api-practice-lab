# 0047 - Library Checkout System

> Difficulty: 🟢 Beginner

## 1. Problem Description

Track book copies, checkouts, due dates, and holds/reservations for
copies currently checked out. A classic beginner-friendly domain for
practicing state transitions (available → checked_out → returned) plus a
simple hold queue.

## 2. Functional Requirements

- [ ] Register a book and its physical copies
- [ ] Check out an available copy to a member (sets due date, e.g. +14 days)
- [ ] Return a copy (becomes available, or transferred to the next hold if a queue exists)
- [ ] Place a hold on a book when no copies are available (FIFO queue)
- [ ] List a member's current checkouts + overdue status
- [ ] List overdue checkouts (library staff view)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/books/{id}/checkout` | Check out an available copy |
| POST | `/copies/{id}/return` | Return a copy |
| POST | `/books/{id}/hold` | Place a hold (only if no copies available) |
| GET | `/members/{id}/checkouts` | Member's checkouts |
| GET | `/checkouts/overdue` | All overdue checkouts |

## 4. Request / Response Examples

### Checkout with no copies available
`409 Conflict`:
```json
{ "error": { "code": "NO_COPIES_AVAILABLE", "message": "All copies are checked out; place a hold instead", "details": {} } }
```

### Return transferring to next hold
`200 OK`:
```json
{ "copy_id": "c1", "status": "checked_out", "transferred_to_hold": "hold_1" }
```

## 5. Constraints

- Due date: +14 days from checkout.
- A member cannot place a hold on a book that currently has an available copy (must check out directly instead).
- Returning a copy with a pending hold queue automatically transitions it to `checked_out` for the next hold in FIFO order, rather than `available`.

## 6. Suggested Database Schema

```sql
CREATE TABLE books (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), title VARCHAR(255) NOT NULL);
CREATE TABLE copies (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), book_id UUID NOT NULL REFERENCES books(id), status VARCHAR(20) NOT NULL DEFAULT 'available');
CREATE TABLE checkouts (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), copy_id UUID NOT NULL REFERENCES copies(id), member_id VARCHAR(100) NOT NULL, due_at TIMESTAMPTZ NOT NULL, returned_at TIMESTAMPTZ);
CREATE TABLE holds (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), book_id UUID NOT NULL REFERENCES books(id), member_id VARCHAR(100) NOT NULL, created_at TIMESTAMPTZ NOT NULL DEFAULT now(), status VARCHAR(20) NOT NULL DEFAULT 'waiting');
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Checkout an available copy | 201, due date +14 days |
| 2 | Checkout with no copies available | 409 |
| 3 | Place a hold when unavailable | 201, queued |
| 4 | Place a hold when a copy is actually available | 400 (should check out directly) |
| 5 | Return with a pending hold | Copy auto-transitions to checked_out for the next hold member, not available |
| 6 | Return with no pending holds | Copy becomes available |
| 7 | Overdue listing | Includes only checkouts past their due date and not yet returned |

## 8. Difficulty Level

🟢 Beginner — clear state machine, no external infra required.

## 9. Concepts Practiced

`crud`, `api-validation`, `error-handling`, `database-integration`

## Stretch Goals (optional)

- Add late fees calculation based on days overdue.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
