# 0045 - Parking Lot Reservation

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Reserve parking spots for a time window, preventing double-booking of the
same spot for overlapping windows, with support for spot-type filtering
(compact/standard/handicap). Similar overlap-prevention shape to 0044 but
applied to a different domain (spots, not people) and adds availability search.

## 2. Functional Requirements

- [ ] Register parking spots with a type
- [ ] Search available spots for a given time window + type
- [ ] Reserve a specific spot for a time window (rejected if overlapping)
- [ ] Cancel a reservation
- [ ] Get a spot's reservations for a date range
- [ ] Auto-release reservations that were never "checked in" within a grace period after start time (no-show handling)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/spots/available?type=&from=&to=` | Search available spots |
| POST | `/reservations` | Reserve a spot |
| POST | `/reservations/{id}/check-in` | Check in (prevents no-show auto-release) |
| DELETE | `/reservations/{id}` | Cancel |
| GET | `/spots/{id}/reservations?from=&to=` | Spot's reservations |

## 4. Request / Response Examples

### Reserve
`409 Conflict` if overlapping:
```json
{ "error": { "code": "SPOT_UNAVAILABLE", "message": "Spot already reserved for an overlapping window", "details": {} } }
```

## 5. Constraints

- Overlap rule same as 0044 (half-open interval comparison).
- Check-in grace period: e.g. 15 minutes after `starts_at`; unchecked reservations past this are auto-released (lazy check on read, or background sweep — document choice).

## 6. Suggested Database Schema

```sql
CREATE TABLE spots (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), type VARCHAR(20) NOT NULL);
CREATE TABLE reservations (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), spot_id UUID NOT NULL REFERENCES spots(id), starts_at TIMESTAMPTZ NOT NULL, ends_at TIMESTAMPTZ NOT NULL, checked_in BOOLEAN NOT NULL DEFAULT false, status VARCHAR(20) NOT NULL DEFAULT 'active');
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Search available spots with no conflicts | Returns all matching type |
| 2 | Search excludes a spot with an overlapping reservation | Confirmed via fixture |
| 3 | Reserve an available spot | 201 |
| 4 | Reserve an overlapping window on the same spot | 409 |
| 5 | Cancel a reservation | Spot becomes available again for that window |
| 6 | Check in before grace period expires | Reservation stays active past grace period |
| 7 | No check-in past grace period | Reservation auto-released, spot available again |

## 8. Difficulty Level

🟡 Intermediate — overlap validation plus time-based auto-release state.

## 9. Concepts Practiced

`crud`, `api-validation`, `background-jobs`, `database-integration`

## Stretch Goals (optional)

- Add pricing tiers by duration/type.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
