# 0017 - OAuth2 Social Login

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Extend problem 0002's auth service with OAuth2 "login with Google/GitHub"
support: redirect the user to a provider, handle the callback with an
authorization code, exchange it for the provider's user info, and either
link it to an existing account (by email) or create a new one — issuing
your own app's JWT session at the end, same shape as 0002's tokens. This
is the OAuth2 Authorization Code flow from the *relying party* side,
which is different (and in some ways trickier) than being the OAuth2
provider.

## 2. Functional Requirements

- [ ] `GET /auth/oauth/{provider}/login` redirects the browser to the
      provider's authorization URL with the right query params (client
      id, redirect uri, scope, a generated `state`)
- [ ] `GET /auth/oauth/{provider}/callback` receives `code` + `state`,
      validates `state` (CSRF protection), exchanges the code for an
      access token with the provider, fetches the provider's user info
- [ ] If an existing account has the same verified email, link this OAuth
      identity to it (don't create a duplicate account)
- [ ] If no matching account exists, create a new user from the OAuth
      profile (email, display name)
- [ ] Issue your own app's JWT access + refresh token pair (reuse 0002's
      shape) after successful login/link
- [ ] Reject a callback with a missing/mismatched `state` (400/403 — CSRF
      protection is the core security property here)
- [ ] Support at least 2 mock/fake providers for testing without real
      Google/GitHub credentials (see Constraints)

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| GET | `/auth/oauth/{provider}/login` | Redirect to provider's auth URL | No |
| GET | `/auth/oauth/{provider}/callback` | Handle provider callback, issue app JWT | No |
| GET | `/users/me` | Get current authenticated user (reused from 0002) | Yes |

## 4. Request / Response Examples

### Login redirect

```http
GET /auth/oauth/google/login
```

`302 Found`
```
Location: https://accounts.google.com/o/oauth2/v2/auth?client_id=...&redirect_uri=...&scope=openid+email+profile&state=8f2e...
```

### Callback success

```http
GET /auth/oauth/google/callback?code=abc123&state=8f2e...
```

`200 OK` (or `302` to a frontend URL with tokens in a fragment, depending
on your design — document the choice):
```json
{
  "access_token": "eyJhbGciOi...",
  "refresh_token": "8f14e45f-...",
  "token_type": "Bearer",
  "expires_in": 900,
  "is_new_user": true
}
```

### Invalid state

`400 Bad Request`:
```json
{
  "error": {
    "code": "INVALID_OAUTH_STATE",
    "message": "state parameter missing or does not match a pending login attempt",
    "details": {}
  }
}
```

## 5. Constraints

- `state`: a random, single-use, short-lived (e.g. 10 min) value generated
  at `/login` time and stored server-side (DB/Redis) keyed to that
  attempt; the callback must reject if `state` is missing, expired, or
  already consumed.
- **You do not need real Google/GitHub OAuth apps for this problem.**
  Build a tiny mock OAuth provider (a second small service/route group in
  the same project, or a truly separate mock project) that implements
  just enough of the Authorization Code flow (an `/authorize` page that
  auto-approves and redirects with a code, a `/token` endpoint, a
  `/userinfo` endpoint) so your real implementation can be tested
  end-to-end without external dependencies. Document this setup in your
  implementation's README.
- Account linking is by verified email match only — never trust a
  provider's email as verified without checking the provider's
  `email_verified` claim/field if available (mock provider should include
  it).
- Token exchange with the provider (code → access token) must happen
  server-side only — the authorization code and provider access token
  must never be exposed to the browser/client.

## 6. Suggested Database Schema

```sql
CREATE TABLE users (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    email VARCHAR(255) UNIQUE NOT NULL,
    display_name VARCHAR(255),
    password_hash VARCHAR(255),  -- nullable: OAuth-only users have no password
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE oauth_identities (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    user_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    provider VARCHAR(50) NOT NULL,
    provider_user_id VARCHAR(255) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    UNIQUE (provider, provider_user_id)
);

CREATE TABLE oauth_states (
    state VARCHAR(100) PRIMARY KEY,
    provider VARCHAR(50) NOT NULL,
    expires_at TIMESTAMPTZ NOT NULL,
    consumed BOOLEAN NOT NULL DEFAULT false,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | `/login` for a supported provider | 302, redirect URL contains client id, redirect uri, and a fresh `state` |
| 2 | `/login` for an unsupported provider | 404 |
| 3 | Callback with valid code + valid, unconsumed state | 200, app JWT issued |
| 4 | Callback with missing `state` | 400 |
| 5 | Callback with a `state` that doesn't match any pending attempt | 400 |
| 6 | Callback with an already-consumed `state` (replay) | 400 |
| 7 | New provider identity + email not in system | New user created, `is_new_user: true` |
| 8 | New provider identity but email matches an existing user | Identity linked to existing user, no duplicate account, `is_new_user: false` |
| 9 | Second login via the same provider identity | Resolves to the same existing user, not a new one |
| 10 | `/users/me` with the issued JWT | 200, correct user profile |

## 8. Difficulty Level

🟡 Intermediate — the OAuth2 Authorization Code flow, CSRF-safe state
handling, and account linking are more involved than basic auth (0002),
but everything needed is mockable without real external OAuth apps.

## 9. Concepts Practiced

`authentication`, `authorization`, `database-integration`,
`api-validation`, `error-handling`, `microservices-communication`
(server-to-server token exchange with the provider)

## Stretch Goals (optional)

- Support a real provider (Google/GitHub) in addition to the mock, behind
  an env-var-driven config, for a genuine end-to-end test.
- Add PKCE (Proof Key for Code Exchange) on top of the Authorization Code
  flow.
- Allow a logged-in user to link/unlink additional OAuth identities to
  their existing account via an authenticated endpoint.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
