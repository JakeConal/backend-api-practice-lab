# 0027 - Leaderboard Ranking Service

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a game/contest leaderboard: submit scores, query a player's current
rank efficiently, and fetch a "top N" and "players around me" view — all
backed by a data structure that supports fast rank queries (Redis sorted
sets are the canonical fit) rather than `ORDER BY score DESC` full-table
scans on every request.

## 2. Functional Requirements

- [ ] Submit/update a player's score for a leaderboard (a player has one
      current score per leaderboard; resubmitting updates it, doesn't
      duplicate)
- [ ] Get a player's current rank + score
- [ ] Get the top N players
- [ ] Get "players around me": a window of ranks centered on the
      requesting player (e.g. 5 above, 5 below)
- [ ] Support multiple independent leaderboards (e.g. per game-mode or
      per-season) via a `leaderboard_id`
- [ ] Reset a leaderboard (clear all scores) — e.g. for season rollover

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| PUT | `/leaderboards/{lbId}/scores/{playerId}` | Submit/update a player's score |
| GET | `/leaderboards/{lbId}/scores/{playerId}` | Get a player's rank + score |
| GET | `/leaderboards/{lbId}/top` | Get top N players |
| GET | `/leaderboards/{lbId}/around/{playerId}` | Get players around a given player's rank |
| POST | `/leaderboards/{lbId}/reset` | Clear all scores |

## 4. Request / Response Examples

### Submit a score

```http
PUT /leaderboards/lb1/scores/p1
{ "score": 4200 }
```
`200 OK`:
```json
{ "player_id": "p1", "score": 4200, "rank": 3 }
```

### Top N

```http
GET /leaderboards/lb1/top?limit=10
```
`200 OK`:
```json
{ "leaderboard_id": "lb1", "entries": [{ "player_id": "p9", "score": 9000, "rank": 1 }, ...] }
```

### Around me

```http
GET /leaderboards/lb1/around/p1?window=5
```
`200 OK`: up to 5 players above + 5 below `p1`'s rank, plus `p1` itself,
ordered by rank.

## 5. Constraints

- Rank is 1-indexed, ties broken by earliest submission time (first to
  reach a score ranks higher among equal scores).
- `score`: any integer (can be negative if the game allows it — don't
  assume non-negative).
- Rank queries (`top`, `around`, single-player rank) must be efficient
  (O(log N) class, e.g. Redis `ZSET` `ZRANK`/`ZRANGE`) — a full sort of
  every player on every request is the anti-pattern this problem exists
  to avoid; document your data structure choice.

## 6. Suggested Database Schema

Redis as primary store for the live leaderboard:
```
ZADD leaderboard:{lbId} {score} {playerId}
ZREVRANK leaderboard:{lbId} {playerId}   -- for rank (0-indexed, add 1)
ZREVRANGE leaderboard:{lbId} 0 {N-1} WITHSCORES  -- top N
```
Optional Postgres table for durability/audit if you want scores to
survive a Redis flush:
```sql
CREATE TABLE score_history (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    leaderboard_id VARCHAR(100) NOT NULL,
    player_id VARCHAR(100) NOT NULL,
    score BIGINT NOT NULL,
    submitted_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Submit a score for a new player | 200, correct rank relative to existing players |
| 2 | Resubmit a higher score for the same player | Rank improves accordingly, no duplicate entry |
| 3 | Get top N with fewer than N players present | Returns all available, no error |
| 4 | Get a player's rank | Matches their position when computing top N manually |
| 5 | Get "around me" near the top of the leaderboard | Window doesn't go negative/out of bounds, returns from rank 1 |
| 6 | Get "around me" for an unknown player | 404 |
| 7 | Reset a leaderboard | Subsequent top N is empty |
| 8 | Two independent leaderboards | Scores on one don't affect ranks on the other |

## 8. Difficulty Level

🟡 Intermediate — requires using an efficient ranked-set data structure
correctly rather than naive full-scan sorting, but no complex concurrency
or multi-service coordination.

## 9. Concepts Practiced

`caching` (Redis as primary store), `database-integration`,
`api-validation`, `system-design` (rank query efficiency)

## Stretch Goals (optional)

- Add time-windowed leaderboards (daily/weekly, auto-rolling).
- Add `observability`: track leaderboard size and query latency.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
