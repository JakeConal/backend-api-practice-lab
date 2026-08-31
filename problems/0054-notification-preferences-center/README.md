# 0054 - Notification Preferences Center

> Difficulty: 🟢 Beginner

## 1. Problem Description

Manage per-user, per-channel, per-category notification preferences
(email/push/SMS x marketing/transactional/security), and expose a
"should I send this notification" check that downstream services call
before sending — with a hard rule that security notifications can never
be fully opted out of.

## 2. Functional Requirements

- [ ] Get a user's full preference matrix (channel x category → enabled/disabled)
- [ ] Update one or more preferences
- [ ] Check-before-send: given user, channel, category → boolean allowed
- [ ] Enforce: `security` category cannot be disabled on any channel (reject the update attempt)
- [ ] Default preferences for a new user (all transactional/security on, marketing off by default)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/users/{id}/notification-preferences` | Full matrix |
| PATCH | `/users/{id}/notification-preferences` | Update one or more |
| GET | `/users/{id}/notification-preferences/check?channel=&category=` | Check-before-send |

## 4. Request / Response Examples

### Attempt to disable security
```json
{ "email": { "security": false } }
```
`400 Bad Request`:
```json
{ "error": { "code": "CANNOT_DISABLE_SECURITY", "message": "Security notifications cannot be disabled", "details": {} } }
```

### Check
```json
{ "allowed": true }
```

## 5. Constraints

- Categories: `marketing`, `transactional`, `security`. Channels: `email`, `push`, `sms`.
- `security` category: always `true` regardless of stored value or update attempts — enforced server-side, not just client-side UX.
- New user default: `security: true`, `transactional: true`, `marketing: false` for all channels.

## 6. Suggested Database Schema

```sql
CREATE TABLE notification_preferences (user_id VARCHAR(100) NOT NULL, channel VARCHAR(20) NOT NULL, category VARCHAR(20) NOT NULL, enabled BOOLEAN NOT NULL, PRIMARY KEY (user_id, channel, category));
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Get preferences for a brand-new user | Returns documented defaults |
| 2 | Update marketing/email to disabled | Persisted, reflected in subsequent GET |
| 3 | Attempt to disable a security category | 400, value remains true |
| 4 | Check-before-send for an enabled combo | `allowed: true` |
| 5 | Check-before-send for a disabled combo | `allowed: false` |
| 6 | Check-before-send for security on any channel | Always `allowed: true` |

## 8. Difficulty Level

🟢 Beginner — a matrix-shaped resource with one hard-coded business invariant.

## 9. Concepts Practiced

`crud`, `api-validation`, `error-handling`

## Stretch Goals (optional)

- Add quiet hours (a time window per user during which non-security notifications are held).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
