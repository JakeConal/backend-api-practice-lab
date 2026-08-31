# 0046 - Movie Seat Booking

> Difficulty: 🟠 Advanced

## 1. Problem Description

Book specific seats for a movie showtime, holding seats briefly during
checkout (reuse the hold/confirm/release pattern from 0013) with the
extra twist that seats are a fixed grid layout and must never be
double-booked under concurrent booking attempts for the same seat.

## 2. Functional Requirements

- [ ] Define a showtime with a seat map (rows x columns)
- [ ] Get seat map with current status (available/held/booked) per seat
- [ ] Hold selected seats for checkout (e.g. 5 min hold)
- [ ] Confirm a hold → seats become permanently booked
- [ ] Release/expire a hold → seats return to available
- [ ] Prevent booking a seat already held by someone else or already booked

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/showtimes` | Create a showtime with seat grid |
| GET | `/showtimes/{id}/seats` | Seat map with status |
| POST | `/showtimes/{id}/hold` | Hold a set of seats |
| POST | `/holds/{id}/confirm` | Confirm booking |
| POST | `/holds/{id}/release` | Release hold |

## 4. Request / Response Examples

### Hold seats
```json
{ "seat_ids": ["A1", "A2"] }
```
`409 Conflict` if any requested seat isn't available:
```json
{ "error": { "code": "SEATS_UNAVAILABLE", "message": "Seats A1 are held or booked", "details": { "unavailable": ["A1"] } } }
```

## 5. Constraints

- Hold TTL: 5 minutes, auto-releases.
- Holding must be all-or-nothing: if any requested seat is unavailable, none are held (no partial hold).
- Concurrent hold requests for overlapping seat sets: exactly the requests whose full set is available succeed.

## 6. Suggested Database Schema

```sql
CREATE TABLE showtimes (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), rows INTEGER NOT NULL, cols INTEGER NOT NULL);
CREATE TABLE seats (showtime_id UUID NOT NULL REFERENCES showtimes(id), seat_id VARCHAR(10) NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'available', hold_id UUID, PRIMARY KEY (showtime_id, seat_id));
CREATE TABLE holds (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), showtime_id UUID NOT NULL, expires_at TIMESTAMPTZ NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'active');
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Get seat map for a new showtime | All seats available |
| 2 | Hold 2 available seats | 201, both marked held |
| 3 | Hold a seat already held by another hold | 409, no partial hold applied |
| 4 | Confirm a hold | Seats become booked permanently |
| 5 | Release a hold | Seats return to available |
| 6 | Hold expires unconfirmed | Seats auto-return to available |
| 7 | Concurrent hold attempts on overlapping seat sets | Only non-conflicting holds succeed |

## 8. Difficulty Level

🟠 Advanced — all-or-nothing atomic multi-row hold under concurrency, same correctness class as 0013 applied to a grid domain.

## 9. Concepts Practiced

`transactions`, `database-integration`, `system-design`, `api-validation`

## Stretch Goals (optional)

- Add pricing tiers by seat row (premium/standard).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
