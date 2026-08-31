# 0025 - API Key Management

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build API key issuance and authentication: a logged-in user creates
scoped API keys (for programmatic access instead of JWT sessions), the
service authenticates incoming requests via an `Authorization: ApiKey
...` header, enforces per-key scopes, and supports revocation and
last-used tracking. This is how most B2B APIs (Stripe, SendGrid, etc.)
handle machine-to-machine auth.

## 2. Functional Requirements

- [ ] Create an API key with a name and a set of scopes (e.g. `read:orders`,
      `write:orders`) — the raw key is shown exactly once at creation
- [ ] List a user's keys (masked, e.g. `sk_live_****1234`), with
      `last_used_at` and `created_at`
- [ ] Revoke a key immediately
- [ ] Protected endpoints authenticate via `Authorization: ApiKey <raw_key>`
      and check the required scope for that endpoint
- [ ] Reject requests with an unknown, revoked, or expired key
- [ ] Reject requests where the key lacks the required scope (403, distinct
      from an invalid key's 401)
- [ ] Update `last_used_at` on every successful authenticated request
      (without adding meaningful latency to every request — document your
      approach, e.g. async/best-effort update)

## 3. API Endpoints

| Method | Path | Description | Auth |
|---|---|---|---|
| POST | `/api-keys` | Create a key | Yes (session) |
| GET | `/api-keys` | List own keys (masked) | Yes (session) |
| DELETE | `/api-keys/{id}` | Revoke a key | Yes (session) |
| GET | `/orders` | Example scoped resource requiring `read:orders` | Yes (ApiKey) |
| POST | `/orders` | Example scoped resource requiring `write:orders` | Yes (ApiKey) |

## 4. Request / Response Examples

### Create a key

`201 Created`:
```json
{
  "id": "key_1",
  "name": "CI pipeline",
  "scopes": ["read:orders"],
  "raw_key": "sk_live_9f2e8c1a4b...",
  "created_at": "2026-08-30T12:00:00Z"
}
```
(`raw_key` never returned again after this response — only the masked
form appears in subsequent list calls.)

### Using the key

```http
GET /orders
Authorization: ApiKey sk_live_9f2e8c1a4b...
```
`200 OK`: normal resource response.

### Insufficient scope

`403 Forbidden`:
```json
{ "error": { "code": "INSUFFICIENT_SCOPE", "message": "This key lacks scope write:orders", "details": { "required": "write:orders" } } }
```

### Revoked/unknown key

`401 Unauthorized`:
```json
{ "error": { "code": "INVALID_API_KEY", "message": "API key is invalid, revoked, or expired", "details": {} } }
```

## 5. Constraints

- Raw key format: a prefix (`sk_live_`) + random secret; only a **hash**
  of the secret is stored server-side, never the raw value — verify
  authentication compares against the hash.
- Masked display: prefix + last 4 characters only.
- Scopes checked per-endpoint via an explicit required-scope declaration
  (middleware/decorator), not ad-hoc string checks scattered through
  handlers.
- Revocation must take effect immediately (no caching a stale "valid" key
  result beyond a very short TTL if you do cache at all).

## 6. Suggested Database Schema

```sql
CREATE TABLE api_keys (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    user_id UUID NOT NULL REFERENCES users(id),
    name VARCHAR(200) NOT NULL,
    key_hash VARCHAR(255) NOT NULL,
    key_prefix VARCHAR(20) NOT NULL,
    last_four VARCHAR(4) NOT NULL,
    scopes TEXT[] NOT NULL,
    revoked BOOLEAN NOT NULL DEFAULT false,
    last_used_at TIMESTAMPTZ,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a key | 201, `raw_key` present |
| 2 | List keys | 200, only masked form shown, `raw_key` absent |
| 3 | Use a valid key with sufficient scope | 200 |
| 4 | Use a valid key lacking the required scope | 403 |
| 5 | Use an unknown key | 401 |
| 6 | Revoke a key, then use it | 401 |
| 7 | `last_used_at` updates after a successful call | Verified via a follow-up list call |
| 8 | Attempt to authenticate with the plaintext key value stored in the DB directly (sanity check) | Fails — only the hash is stored, confirming raw key isn't recoverable from storage |

## 8. Difficulty Level

🟡 Intermediate — hashed-secret storage, scope-based authorization
middleware, and revocation semantics beyond basic session auth.

## 9. Concepts Practiced

`authentication`, `authorization`, `database-integration`,
`error-handling`, `api-validation`

## Stretch Goals (optional)

- Add key expiration dates.
- Add `rate-limiting` per key instead of per IP.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
