# 0030 - Email Verification Flow

> Difficulty: 🟢 Beginner

## 1. Problem Description

Build the standard "verify your email" flow: after registration, a user
account is `unverified`; a verification link/token is issued (returned
directly for testability, would be emailed in production); visiting it
marks the account verified; unverified accounts are blocked from certain
actions until verified. A good second beginner-adjacent problem for
practicing token-based confirmation flows without full auth complexity.

## 2. Functional Requirements

- [ ] Register a user (starts `unverified`)
- [ ] Issue a verification token (on registration, and re-issuable via a
      "resend" endpoint)
- [ ] Verify via `POST /verify-email` with the token — marks the account
      verified, consumes the token
- [ ] Reject expired or already-consumed tokens
- [ ] A protected example endpoint (`POST /posts`) requires a verified
      account (403 if not verified, distinct from 401 unauthenticated)
- [ ] Resend cannot be spammed: enforce a minimum interval between resend
      requests for the same account

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/register` | Register (issues a verification token) |
| POST | `/verify-email` | Verify with a token |
| POST | `/resend-verification` | Reissue a token (rate-limited) |
| POST | `/posts` | Example endpoint requiring a verified account |

## 4. Request / Response Examples

### Register

`201 Created`:
```json
{ "id": "u1", "email": "alice@example.com", "verified": false, "verification_token": "vt_abc123" }
```

### Verify

```http
POST /verify-email
{ "token": "vt_abc123" }
```
`200 OK`:
```json
{ "id": "u1", "verified": true }
```

### Blocked unverified action

`403 Forbidden`:
```json
{ "error": { "code": "EMAIL_NOT_VERIFIED", "message": "Verify your email before performing this action", "details": {} } }
```

### Resend too soon

`429 Too Many Requests`:
```json
{ "error": { "code": "RESEND_TOO_SOON", "message": "Please wait before requesting another verification email", "details": { "retry_after": 45 } } }
```

## 5. Constraints

- Token: single-use, expires after e.g. 24h.
- Resend minimum interval: e.g. 60 seconds between requests.
- Verifying an already-verified account with a stale token is a no-op
  200, not an error (idempotent from the user's perspective).

## 6. Suggested Database Schema

```sql
CREATE TABLE users (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), email VARCHAR(255) UNIQUE NOT NULL, verified BOOLEAN NOT NULL DEFAULT false);
CREATE TABLE verification_tokens (
    token VARCHAR(100) PRIMARY KEY,
    user_id UUID NOT NULL REFERENCES users(id),
    expires_at TIMESTAMPTZ NOT NULL,
    consumed BOOLEAN NOT NULL DEFAULT false,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Register | 201, `verified: false`, token issued |
| 2 | Verify with correct token | 200, `verified: true` |
| 3 | Verify with expired token | 400 |
| 4 | Verify with already-consumed token | 400 |
| 5 | Unverified account attempts protected action | 403 |
| 6 | Verified account performs protected action | 200/201 |
| 7 | Resend immediately after registering | 429 |
| 8 | Resend after the interval has passed | 200, new token issued, old token now invalid |

## 8. Difficulty Level

🟢 Beginner — single token lifecycle and one gated action; simpler than
full auth (0002) but introduces token expiry/consumption for the first
time in the problem set.

## 9. Concepts Practiced

`authentication`, `authorization`, `api-validation`, `error-handling`,
`rate-limiting`

## Stretch Goals (optional)

- Merge with problem 0002's login so unverified users get a distinct
  login-time warning.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
