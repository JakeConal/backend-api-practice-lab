# 0028 - Live Poll with Real-Time Results

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a live-polling feature (think Slido/Kahoot): create a poll with
options, participants vote once each, and everyone watching the poll sees
result percentages update in real time as votes come in — via WebSocket,
broadcast to all connected clients for that poll. Combines vote-once
enforcement with real-time aggregate broadcast.

## 2. Functional Requirements

- [ ] Create a poll with a question and 2+ options
- [ ] Vote on a poll (one vote per `voter_id` per poll — revoting changes
      their existing vote rather than adding a second one)
- [ ] `WS /polls/{id}/watch` — connect to receive live result updates;
      immediately receive current tallies on connect, then a push after
      every vote/revote
- [ ] Close a poll (no further votes accepted; watchers get a final
      "closed" message)
- [ ] Get current results via REST too (for clients not using WebSocket)

## 3. API Endpoints

### REST
| Method | Path | Description |
|---|---|---|
| POST | `/polls` | Create a poll |
| POST | `/polls/{id}/vote` | Cast/change a vote |
| POST | `/polls/{id}/close` | Close the poll |
| GET | `/polls/{id}/results` | Get current results |

### WebSocket
| Path | Description |
|---|---|
| `WS /polls/{id}/watch` | Live result updates |

## 4. Request / Response Examples

### Vote

```http
POST /polls/poll1/vote
{ "voter_id": "u1", "option_id": "opt_a" }
```
`200 OK`:
```json
{ "poll_id": "poll1", "voter_id": "u1", "option_id": "opt_a" }
```

### WebSocket push after each vote

```json
{
  "type": "results",
  "poll_id": "poll1",
  "total_votes": 42,
  "options": [
    { "id": "opt_a", "label": "Yes", "votes": 30, "percentage": 71.4 },
    { "id": "opt_b", "label": "No", "votes": 12, "percentage": 28.6 }
  ]
}
```

### Poll closed message

```json
{ "type": "closed", "poll_id": "poll1" }
```

## 5. Constraints

- One active vote per `voter_id` per poll; revoting updates it (verify
  totals reflect the change, not a duplicate count).
- Voting on a closed poll is rejected (409).
- Percentage calculation rounds sensibly and sums to ~100% (floating point
  rounding acceptable, document your rounding approach).
- Every connected watcher for a poll must receive every update — same
  broadcast-scoping requirement as problem 0008.

## 6. Suggested Database Schema

```sql
CREATE TABLE polls (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), question TEXT NOT NULL, closed BOOLEAN NOT NULL DEFAULT false);
CREATE TABLE poll_options (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), poll_id UUID NOT NULL REFERENCES polls(id), label VARCHAR(200) NOT NULL);
CREATE TABLE poll_votes (
    poll_id UUID NOT NULL REFERENCES polls(id),
    voter_id VARCHAR(100) NOT NULL,
    option_id UUID NOT NULL REFERENCES poll_options(id),
    PRIMARY KEY (poll_id, voter_id)
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a poll | 201 |
| 2 | Connect to watch, then vote via REST | Watcher receives updated results push |
| 3 | Revote (same voter, different option) | Totals move from old option to new, no double-count |
| 4 | Two watchers connected | Both receive every update |
| 5 | Vote on a closed poll | 409 |
| 6 | Close a poll | Connected watchers receive a `closed` message |
| 7 | GET results matches the last WebSocket push | Consistent between REST and WS views |

## 8. Difficulty Level

🟠 Advanced — real-time broadcast (same class of problem as 0008) plus
vote-once/revote correctness and live aggregate computation.

## 9. Concepts Practiced

`websockets`, `crud`, `api-validation`, `error-handling`, `system-design`

## Stretch Goals (optional)

- Add `authorization`: only the poll creator can close it.
- Support multi-select polls (more than one option per voter).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
