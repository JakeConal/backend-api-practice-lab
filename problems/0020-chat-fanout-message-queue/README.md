# 0020 - Chat Fan-out via Message Queue

> Difficulty: 🔴 Expert / System Design

## 1. Problem Description

Build a multi-room chat backend where sending a message publishes it to a
real message broker (RabbitMQ, Redis Streams, or NATS — pick one), and
every server instance subscribed to that room's topic fans it out to its
own locally-connected WebSocket clients. This is the architecture real
chat products use to scale WebSockets horizontally: a single in-memory
broadcast (like problem 0008's) only works within one process, so this
problem specifically requires you to run (or at least design/document
convincingly, if you can't run two live instances locally) **multiple
server instances** and prove messages fan out across all of them via the
broker, not just within one process's memory.

## 2. Functional Requirements

- [ ] Create a chat room
- [ ] `POST /rooms/{id}/messages` publishes a message to the room's topic
      on the broker (not directly broadcast in-process)
- [ ] `WS /rooms/{id}/connect` — a WebSocket client joins a room; the
      server instance subscribes to that room's broker topic (if not
      already subscribed) and forwards every message received from the
      broker to its locally-connected clients for that room
- [ ] Messages persist to a DB for history, independent of delivery
      (broker delivery is for real-time fan-out; DB is the durable record)
- [ ] `GET /rooms/{id}/messages` returns message history (paginated),
      served from the DB, not the broker
- [ ] At-least-once delivery is acceptable (a client may rarely see a
      duplicate real-time message) but **no message should be silently
      lost** between publish and every currently-connected client seeing
      it
- [ ] Document, in your implementation's README, how you verified
      cross-instance fan-out (either two real running instances behind a
      shared broker, or a clearly reasoned walkthrough if running two
      full instances locally isn't practical for your setup)

## 3. API Endpoints

### REST

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/rooms` | Create a room | No |
| POST | `/rooms/{id}/messages` | Publish a message to the room | No |
| GET | `/rooms/{id}/messages` | Get message history (paginated, from DB) | No |

### WebSocket

| Path | Description |
|---|---|
| `WS /rooms/{id}/connect` | Join a room; receive real-time messages fanned out via the broker |

## 4. Request / Response Examples

### Publish a message

```http
POST /rooms/room_1/messages
Content-Type: application/json

{ "author_id": "u1", "body": "hey everyone" }
```

`202 Accepted`:
```json
{ "id": "msg_1", "room_id": "room_1", "author_id": "u1", "body": "hey everyone", "created_at": "2026-08-30T12:00:00Z" }
```
(202, not 201 — publishing to the broker and persisting are both
asynchronous/best-effort from the caller's point of view, though for this
problem's grading purposes both should reliably complete quickly.)

### WebSocket message received by a connected client

```json
{ "type": "message", "room_id": "room_1", "id": "msg_1", "author_id": "u1", "body": "hey everyone", "created_at": "2026-08-30T12:00:00Z" }
```

### Message history

```http
GET /rooms/room_1/messages?page=1&page_size=50
```

`200 OK`:
```json
{
  "items": [
    { "id": "msg_1", "author_id": "u1", "body": "hey everyone", "created_at": "2026-08-30T12:00:00Z" }
  ],
  "page": 1,
  "page_size": 50,
  "total": 1
}
```

## 5. Constraints

- `body`: required, 1-2000 characters.
- The broker (RabbitMQ/Redis Streams/NATS — your choice, document it) is
  the *only* mechanism by which one server instance learns about a
  message published via a different instance — no direct
  process-to-process calls, no shared in-memory state between instances.
- Message persistence to the DB must not be skipped if the broker publish
  succeeds but a client happens to be offline — history via `GET
  /rooms/{id}/messages` must be complete regardless of who was connected
  at publish time.
- A client connecting to a room must not miss messages published in the
  brief gap between HTTP-accepting the connection and the WebSocket
  subscription actually being established — document how you avoid this
  race (e.g. subscribe before upgrading, or replay the last few seconds
  from DB on connect).

## 6. Suggested Database Schema

```sql
CREATE TABLE rooms (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    name VARCHAR(200) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE messages (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    room_id UUID NOT NULL REFERENCES rooms(id) ON DELETE CASCADE,
    author_id VARCHAR(100) NOT NULL,
    body VARCHAR(2000) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX idx_messages_room_created ON messages(room_id, created_at DESC);
```
Broker topic naming: one topic/stream per room (e.g. `chat.room.{id}`),
so instances only subscribe to rooms they actually have connected clients
for.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a room | 201 |
| 2 | Connect to a room via WebSocket, then publish a message via REST | Connected client receives the message in real time |
| 3 | Two clients connected to the same room (same server instance) | Both receive every published message |
| 4 | Publish a message, then fetch history | Message present in `GET /rooms/{id}/messages` |
| 5 | Client connects after messages already exist | History endpoint still returns them (real-time channel is for *new* messages only, not backfill — unless you choose to also replay recent history on connect, documented as a stretch) |
| 6 | **Cross-instance fan-out**: run two server instances sharing one broker+DB; connect a client to instance A, publish via instance B | Client on instance A receives the message — this is the core exercise; document exactly how you tested this |
| 7 | Publish with empty `body` | 400 |
| 8 | Publish to a nonexistent room | 404 |
| 9 | Pagination of message history | Page 2 returns the correct older slice |

## 8. Difficulty Level

🔴 Expert / System Design — requires standing up a real broker, correctly
separating the durable-storage path from the real-time-fanout path, and
demonstrating (not just implementing) cross-instance delivery — this is
the hardest problem in the set, matching the Expert rubric in
`docs/difficulty-levels.md`.

## 9. Concepts Practiced

`message-queues`, `websockets`, `event-driven`, `database-integration`,
`system-design` (horizontal scaling of real-time connections)

## Stretch Goals (optional)

- Add `authentication`/`authorization`: only room members may connect or
  post.
- Add typing indicators / presence (who's currently in the room) as a
  second, ephemeral (non-persisted) real-time channel.
- Add `observability`: connected-client count per instance per room.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
