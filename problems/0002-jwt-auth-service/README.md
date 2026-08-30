# 0002 - JWT Auth Service

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a standalone authentication service: user registration, login issuing
a JWT access token (+ refresh token), token refresh, logout (refresh token
revocation), and a protected `/me` endpoint. This is the auth building
block later problems (and real projects) can plug in front of.

## 2. Functional Requirements

- [ ] Register with email + password (password hashed, never stored/returned
      in plaintext)
- [ ] Login returns a short-lived JWT access token + a longer-lived refresh
      token
- [ ] Access token required (via `Authorization: Bearer`) on protected routes
- [ ] `/auth/refresh` exchanges a valid refresh token for a new access token
- [ ] `/auth/logout` revokes the given refresh token
- [ ] `/users/me` returns the authenticated user's profile
- [ ] Reject duplicate email registration
- [ ] Reject wrong password / unknown email on login with the same generic
      error (don't leak which one was wrong)
- [ ] Expired/invalid/tampered tokens rejected with 401

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/auth/register` | Create a new user | No |
| POST | `/auth/login` | Authenticate, get tokens | No |
| POST | `/auth/refresh` | Exchange refresh token for new access token | No (refresh token in body) |
| POST | `/auth/logout` | Revoke a refresh token | No (refresh token in body) |
| GET | `/users/me` | Get current authenticated user | Yes (Bearer access token) |

## 4. Request / Response Examples

### Register

```http
POST /auth/register
Content-Type: application/json

{ "email": "alice@example.com", "password": "correct-horse-battery-staple" }
```

`201 Created`:
```json
{
  "id": "3fa85f64-5717-4562-b3fc-2c963f66afa6",
  "email": "alice@example.com",
  "created_at": "2026-08-30T12:00:00Z"
}
```

### Login

```http
POST /auth/login
Content-Type: application/json

{ "email": "alice@example.com", "password": "correct-horse-battery-staple" }
```

`200 OK`:
```json
{
  "access_token": "eyJhbGciOi...",
  "refresh_token": "8f14e45f-...",
  "token_type": "Bearer",
  "expires_in": 900
}
```

### Protected route

```http
GET /users/me
Authorization: Bearer eyJhbGciOi...
```

`200 OK`:
```json
{ "id": "3fa85f64-...", "email": "alice@example.com" }
```

### Auth error

`401 Unauthorized`:
```json
{
  "error": {
    "code": "INVALID_CREDENTIALS",
    "message": "Email or password is incorrect",
    "details": {}
  }
}
```

## 5. Constraints

- Passwords: min 8 characters; hashed with bcrypt/argon2 (never plaintext,
  never logged).
- Access token TTL: 15 minutes. Refresh token TTL: 7 days.
- JWT signed with HS256 (or RS256 as a stretch), secret/key via env var,
  never hardcoded.
- Refresh tokens must be revocable (stored server-side — DB row or Redis
  set — not purely stateless).
- Generic `INVALID_CREDENTIALS` error for both wrong-password and
  unknown-email cases.

## 6. Suggested Database Schema

```sql
CREATE TABLE users (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    email VARCHAR(255) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE refresh_tokens (
    token UUID PRIMARY KEY,
    user_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    expires_at TIMESTAMPTZ NOT NULL,
    revoked BOOLEAN NOT NULL DEFAULT false,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Register with new email | 201 |
| 2 | Register with existing email | 409, error envelope |
| 3 | Register with weak password (<8 chars) | 400 |
| 4 | Login with correct credentials | 200, both tokens returned |
| 5 | Login with wrong password | 401, generic `INVALID_CREDENTIALS` |
| 6 | Login with unknown email | 401, same generic error as #5 |
| 7 | Access `/users/me` with valid access token | 200 |
| 8 | Access `/users/me` with no token | 401 |
| 9 | Access `/users/me` with expired token | 401 |
| 10 | Access `/users/me` with tampered signature | 401 |
| 11 | Refresh with valid refresh token | 200, new access token |
| 12 | Refresh with revoked/expired refresh token | 401 |
| 13 | Logout revokes refresh token; subsequent refresh fails | 401 on the follow-up refresh |

## 8. Difficulty Level

🟡 Intermediate — real auth flow, real DB for revocable refresh tokens,
consistent error handling across auth failure modes. Matches Intermediate
in `docs/difficulty-levels.md`.

## 9. Concepts Practiced

`authentication`, `authorization`, `database-integration`, `api-validation`,
`error-handling`

## Stretch Goals (optional)

- Add role-based `authorization` (`admin` vs `user`) gating a new admin-only
  endpoint.
- Add refresh token rotation (each refresh invalidates the old token).
- Rate-limit `/auth/login` to blunt brute-force attempts (`rate-limiting`).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
