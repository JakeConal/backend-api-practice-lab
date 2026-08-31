# 0069 - Multi-Device Session Management

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Track a user's active login sessions across multiple devices (like
"manage your devices" in most modern apps): list active sessions with
device/location metadata, revoke one specific session or all sessions
except the current one, and auto-expire idle sessions.

## 2. Functional Requirements

- [ ] Create a session on login (device info, IP, user agent)
- [ ] List all active sessions for a user, flagging the current one
- [ ] Revoke a specific session by id (forces logout on that device)
- [ ] Revoke all sessions except the current one ("log out everywhere else")
- [ ] Validate a session token on each request (used internally by other endpoints)
- [ ] Auto-expire sessions idle past a timeout (e.g. 30 days)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/sessions` | Create (login) |
| GET | `/sessions` | List current user's active sessions |
| DELETE | `/sessions/{id}` | Revoke one session |
| DELETE | `/sessions/others` | Revoke all except current |
| GET | `/sessions/validate` | Validate the calling session's token |

## 4. Request / Response Examples

### List
```json
{ "items": [{ "id": "s1", "device": "Chrome on Windows", "ip": "203.0.113.5", "created_at": "2026-08-20T10:00:00Z", "last_active_at": "2026-08-30T09:00:00Z", "is_current": true }, { "id": "s2", "device": "Safari on iPhone", "is_current": false }] }
```

### Revoke a session that isn't the caller's own
`403 Forbidden` (cannot revoke another user's session, even by guessing an id).

## 5. Constraints

- A session can only be revoked by its owning user (ownership check even on a valid session id).
- Revoking the CURRENT session via `/sessions/{id}` is allowed and immediately invalidates the caller's own token too.
- `/sessions/others` never revokes the current session, only all others.
- Idle timeout: 30 days since `last_active_at`; validated lazily on use or via a background sweep (document choice).

## 6. Suggested Database Schema

```sql
CREATE TABLE sessions (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), user_id VARCHAR(100) NOT NULL, device VARCHAR(255), ip VARCHAR(45), created_at TIMESTAMPTZ NOT NULL DEFAULT now(), last_active_at TIMESTAMPTZ NOT NULL DEFAULT now(), revoked BOOLEAN NOT NULL DEFAULT false);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Login creates a session | 201 |
| 2 | List sessions | Includes all active, current flagged |
| 3 | Revoke another of your own sessions | 204, that session's token now invalid |
| 4 | Attempt to revoke a different user's session | 403 |
| 5 | Revoke all others | Current session remains valid, all others invalidated |
| 6 | Validate an expired/revoked token | Invalid |
| 7 | Idle session past timeout | Auto-expired, validation fails |

## 8. Difficulty Level

🟡 Intermediate — ownership-scoped resource management plus session lifecycle/expiry.

## 9. Concepts Practiced

`authentication`, `authorization`, `database-integration`, `error-handling`

## Stretch Goals (optional)

- Add anomaly detection (flag a new session from an unusual location/device, optionally requiring re-verification).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
