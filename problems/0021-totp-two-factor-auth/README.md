# 0021 - TOTP Two-Factor Authentication

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Add TOTP (Time-based One-Time Password, RFC 6238 — the "Google
Authenticator" standard) two-factor auth on top of a basic login (reuse
0002's login as the first factor). After enabling 2FA, login becomes a
two-step flow: password succeeds → a short-lived "MFA pending" token is
issued → the client submits a 6-digit TOTP code to complete login.

## 2. Functional Requirements

- [ ] `POST /2fa/enroll` generates a TOTP secret + provisioning URI (for
      QR code generation client-side) for the logged-in user, not yet active
- [ ] `POST /2fa/verify-enrollment` confirms enrollment by submitting a
      valid code generated from the secret; only then does 2FA become
      required on future logins
- [ ] Login with 2FA enabled: password step returns a `mfa_required` +
      short-lived `mfa_token` instead of full tokens
- [ ] `POST /2fa/login` exchanges `mfa_token` + a valid 6-digit code for
      the real access/refresh token pair
- [ ] Provide 10 single-use backup codes at enrollment time, any one of
      which can substitute for a TOTP code exactly once
- [ ] `POST /2fa/disable` requires the current password + a valid code

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/2fa/enroll` | Start enrollment, get secret + backup codes | Yes |
| POST | `/2fa/verify-enrollment` | Confirm enrollment with a valid code | Yes |
| POST | `/2fa/disable` | Disable 2FA | Yes |
| POST | `/auth/login` | Step 1: password (reused from 0002, returns `mfa_required` if enabled) | No |
| POST | `/2fa/login` | Step 2: complete login with a code | No (mfa_token in body) |

## 4. Request / Response Examples

### Enroll

`201 Created`:
```json
{
  "secret": "JBSWY3DPEHPK3PXP",
  "provisioning_uri": "otpauth://totp/MyApp:alice@example.com?secret=JBSWY3DPEHPK3PXP&issuer=MyApp",
  "backup_codes": ["a1b2c3", "d4e5f6", "..."]
}
```

### Login step 1 (2FA enabled)

`200 OK`:
```json
{ "mfa_required": true, "mfa_token": "mfat_9f2e...", "expires_in": 300 }
```

### Login step 2

```http
POST /2fa/login
{ "mfa_token": "mfat_9f2e...", "code": "123456" }
```
`200 OK`: standard access/refresh token pair (0002 shape).

### Invalid code

`401 Unauthorized`:
```json
{ "error": { "code": "INVALID_TOTP_CODE", "message": "Code is invalid or expired", "details": {} } }
```

## 5. Constraints

- TOTP: 6-digit, 30-second window, allow ±1 window of clock drift.
- `mfa_token`: single-use, 5-minute TTL.
- Each backup code usable exactly once; using one marks it consumed.
- Secret never returned again after enrollment except during the
  enrollment response itself.

## 6. Suggested Database Schema

```sql
CREATE TABLE user_2fa (
    user_id UUID PRIMARY KEY REFERENCES users(id),
    secret VARCHAR(100) NOT NULL,
    enabled BOOLEAN NOT NULL DEFAULT false,
    enrolled_at TIMESTAMPTZ
);
CREATE TABLE backup_codes (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    user_id UUID NOT NULL REFERENCES users(id),
    code_hash VARCHAR(255) NOT NULL,
    used_at TIMESTAMPTZ
);
CREATE TABLE mfa_tokens (
    token VARCHAR(100) PRIMARY KEY,
    user_id UUID NOT NULL REFERENCES users(id),
    expires_at TIMESTAMPTZ NOT NULL,
    consumed BOOLEAN NOT NULL DEFAULT false
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Enroll | 201, secret + 10 backup codes returned |
| 2 | Verify enrollment with correct code | 200, 2FA now enabled |
| 3 | Verify enrollment with wrong code | 401, 2FA still not enabled |
| 4 | Login with 2FA enabled | Step 1 returns `mfa_required: true`, not full tokens |
| 5 | Complete login with valid code | 200, full token pair |
| 6 | Complete login with expired `mfa_token` | 401 |
| 7 | Complete login with a valid backup code | 200, that code now consumed |
| 8 | Reuse the same backup code | 401 |
| 9 | Disable 2FA with correct password + code | 200, subsequent login is single-step again |

## 8. Difficulty Level

🟡 Intermediate — TOTP algorithm correctness (RFC 6238) and a two-step
login state machine, on top of existing auth infra.

## 9. Concepts Practiced

`authentication`, `api-validation`, `error-handling`, `database-integration`

## Stretch Goals (optional)

- Add rate-limiting on `/2fa/login` code attempts.
- Support WebAuthn/passkeys as an alternate second factor.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
