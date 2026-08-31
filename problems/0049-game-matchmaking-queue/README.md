# 0049 - Game Matchmaking Queue

> Difficulty: 🟠 Advanced

## 1. Problem Description

Match players into games based on skill rating (ELO-style), widening the
acceptable skill gap the longer a player waits, and forming a match as
soon as enough compatible players are found — a background matchmaking
loop, not a request/response match.

## 2. Functional Requirements

- [ ] Join the queue with a player id and skill rating
- [ ] Background matcher runs periodically: groups queued players into
      matches of N (e.g. 2 for 1v1) where skill difference is within a
      threshold that widens over wait time (e.g. ±50 at 0s, ±200 at 60s)
- [ ] Poll queue status: `waiting` (with estimated wait) or `matched` (with match id + opponents)
- [ ] Leave the queue before being matched
- [ ] Get match details once matched

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/queue/join` | Join matchmaking |
| GET | `/queue/status/{playerId}` | Poll status |
| DELETE | `/queue/{playerId}` | Leave queue |
| GET | `/matches/{id}` | Get match details |

## 4. Request / Response Examples

### Status while waiting
```json
{ "player_id": "p1", "status": "waiting", "queued_since": "2026-08-30T12:00:00Z", "current_skill_range": 75 }
```

### Status once matched
```json
{ "player_id": "p1", "status": "matched", "match_id": "m1" }
```

## 5. Constraints

- Skill range widening: linear or step function, document exact formula.
- A player is matched with exactly one compatible group per matching run — never double-matched.
- Leaving the queue after being matched (race) is rejected — matched players cannot leave, they can only be told to play or the match handles cancellation separately.

## 6. Suggested Database Schema

```sql
CREATE TABLE queue_entries (player_id VARCHAR(100) PRIMARY KEY, skill_rating INTEGER NOT NULL, queued_at TIMESTAMPTZ NOT NULL DEFAULT now(), status VARCHAR(20) NOT NULL DEFAULT 'waiting', match_id UUID);
CREATE TABLE matches (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), player_ids TEXT[] NOT NULL, created_at TIMESTAMPTZ NOT NULL DEFAULT now());
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Two players with close skill join | Matched together within one matching cycle |
| 2 | Two players with a huge skill gap join and immediately check status | Both still `waiting` |
| 3 | Same two players, simulate time passing (widen the range) | Eventually matched as range widens |
| 4 | Player leaves before matched | Removed from queue, status check returns 404 |
| 5 | Player leaves after matched | Rejected (already matched) |
| 6 | Three compatible players, match size 2 | Two matched, one remains waiting |

## 8. Difficulty Level

🟠 Advanced — a background matching algorithm with time-based fairness widening, correctness under concurrent joins.

## 9. Concepts Practiced

`background-jobs`, `system-design`, `database-integration`, `api-validation`

## Stretch Goals (optional)

- Support party/group queueing (multiple players joining together, matched as a unit).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
