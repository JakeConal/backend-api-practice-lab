# 0068 - Password Reset Flow

> Difficulty: 🟢 Beginner

## 1. Problem Description

The standard "forgot password" flow: request a reset link, validate a
single-use time-limited token, set a new password — with careful
attention to not leaking whether an email address is registered
(enumeration protection), a classic beginner auth exercise distinct from
0030 (which is email *verification* on signup, not password recovery).

## 2. Functional Requirements

- [ ] Request a password reset for an email — always returns the same
      generic response whether or not the email is registered (no
      enumeration leak)
- [ ] If registered, generate a single-use token with an expiry (e.g. 30 min), simulate sending it
- [ ] Validate a reset token (without consuming it) — used by frontend to show/hide the reset form
- [ ] Complete the reset: consume the token, set new password, invalidate all other active sessions/tokens for that user
- [ ] Reject reused, expired, or unknown tokens

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/password-reset/request` | Request reset (always same response) |
| GET | `/password-reset/validate?token=` | Check token validity |
| POST | `/password-reset/complete` | Set new password with token |

## 4. Request / Response Examples

### Request (always identical response)
```json
{ "message": "If that email is registered, a reset link has been sent." }
```
(returned for both registered and unregistered emails — same status code, same body shape)

### Complete with expired token
`400 Bad Request`: `{ "error": { "code": "TOKEN_EXPIRED", "message": "This reset token has expired", "details": {} } }`

## 5. Constraints

- Enumeration protection: request endpoint response is byte-identical
  regardless of email registration status; timing should also not
  meaningfully differ (avoid an obvious early-return for unknown emails).
- Token: single-use, 30-minute expiry, cryptographically random (not
  guessable/sequential).
- Completing a reset invalidates all other tokens/sessions for that user (a stolen token can't be used after the legitimate reset happens, and vice versa).

## 6. Suggested Database Schema

```sql
CREATE TABLE password_reset_tokens (token VARCHAR(100) PRIMARY KEY, user_id VARCHAR(100) NOT NULL, expires_at TIMESTAMPTZ NOT NULL, used BOOLEAN NOT NULL DEFAULT false);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Request reset for a registered email | Generic success response, token generated internally |
| 2 | Request reset for an unregistered email | Identical generic success response |
| 3 | Validate a fresh valid token | Valid |
| 4 | Validate an expired token | Invalid |
| 5 | Complete reset with a valid token | Password changed, token consumed |
| 6 | Reuse an already-consumed token | Rejected |
| 7 | Complete with an unknown token | Rejected, generic error (don't reveal whether format vs existence was the issue) |

## 8. Difficulty Level

🟢 Beginner — a well-known flow, main learning value is the enumeration-protection discipline.

## 9. Concepts Practiced

`authentication`, `api-validation`, `error-handling`, `input-sanitization`

## Stretch Goals (optional)

- Add rate limiting per email/IP on the request endpoint to prevent reset-spam abuse.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
