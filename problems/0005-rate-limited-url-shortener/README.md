# 0005 - Rate-Limited URL Shortener

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a URL shortener: given a long URL, generate a short code; redirect
`GET /{code}` to the original URL; track click counts. Layer in per-client
rate limiting on the creation endpoint and (optionally) caching on the
hot redirect path. This is the first "advanced" problem — it composes a
datastore, a cache, and a rate limiter, and forces you to think about
read/write-hot-path tradeoffs.

## 2. Functional Requirements

- [ ] Shorten a URL: given a valid long URL, return a short code + full
      short URL
- [ ] Redirect `GET /{code}` → 302 to the original long URL
- [ ] Track and expose click count per short code
- [ ] Optional custom alias (user-chosen code) with collision rejection
- [ ] Optional expiration date per short URL; expired codes 410 Gone
- [ ] Rate limit URL creation per client (e.g. by IP or API key): N
      requests per minute, returning 429 with `Retry-After` when exceeded
- [ ] Redirect path should be fast under repeated hits to the same code —
      justify (and ideally implement) caching here

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/urls` | Create a short URL | No (rate-limited by IP) |
| GET | `/urls/{code}` | Get metadata (original url, clicks, created_at) | No |
| GET | `/{code}` | Redirect to the original URL | No |
| DELETE | `/urls/{code}` | Delete a short URL | No (or admin-only as stretch) |

## 4. Request / Response Examples

### Create

```http
POST /urls
Content-Type: application/json

{ "url": "https://example.com/some/very/long/path?with=query", "custom_alias": "my-link" }
```

`201 Created`:
```json
{
  "code": "my-link",
  "short_url": "http://localhost:8080/my-link",
  "original_url": "https://example.com/some/very/long/path?with=query",
  "clicks": 0,
  "expires_at": null,
  "created_at": "2026-08-30T12:00:00Z"
}
```

### Redirect

```http
GET /my-link
```

`302 Found`, `Location: https://example.com/some/very/long/path?with=query`

### Rate limited

`429 Too Many Requests`:
```json
{
  "error": {
    "code": "RATE_LIMIT_EXCEEDED",
    "message": "Too many URL creation requests. Try again later.",
    "details": { "limit": 10, "window_seconds": 60 }
  }
}
```
Headers: `Retry-After: 37`

### Expired code

`410 Gone`:
```json
{
  "error": {
    "code": "URL_EXPIRED",
    "message": "Short URL my-link expired on 2026-08-01T00:00:00Z",
    "details": {}
  }
}
```

## 5. Constraints

- Auto-generated codes: 6-8 char base62, collision-checked before insert.
- Custom alias: 3-30 chars, `[a-zA-Z0-9-_]`, must not collide with an
  existing code.
- URL validation: must be a well-formed `http`/`https` URL; reject others
  (400).
- Rate limit: 10 creations/minute per IP (or API key) — document the
  chosen algorithm (token bucket, fixed window, sliding window) in the
  implementation's own README.
- Click counting must be safe under concurrent redirects (no lost updates
  — use an atomic increment, not read-then-write).

## 6. Suggested Database Schema

```sql
CREATE TABLE short_urls (
    code VARCHAR(30) PRIMARY KEY,
    original_url TEXT NOT NULL,
    clicks BIGINT NOT NULL DEFAULT 0,
    expires_at TIMESTAMPTZ,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

Cache (if implemented): `code -> original_url` in Redis with a TTL, refreshed
on read (cache-aside) and invalidated on delete.

Rate limiter state: in-memory (single instance) or Redis (multi-instance) —
`rate_limit:{ip}` counter/window key.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create with valid URL, no alias | 201, generated code returned |
| 2 | Create with invalid URL (`not-a-url`) | 400 |
| 3 | Create with custom alias not taken | 201, code == alias |
| 4 | Create with custom alias already taken | 409 |
| 5 | Redirect with valid code | 302, correct `Location` header |
| 6 | Redirect with unknown code | 404 |
| 7 | Redirect with expired code | 410 |
| 8 | Click count increments after each redirect | Metadata `clicks` reflects N after N redirects |
| 9 | Exceed rate limit on creation | 429 with `Retry-After` header, then succeeds again after the window |
| 10 | Concurrent redirects to same code | Final click count == exact number of redirects (no race lost updates) |
| 11 | Delete then redirect | 404 on subsequent redirect |

## 8. Difficulty Level

🟠 Advanced — composes persistence + rate limiting + (optionally) caching,
requires concurrency-safe counters, and needs explicit tradeoff reasoning
about the redirect hot path. Matches Advanced in `docs/difficulty-levels.md`.

## 9. Concepts Practiced

`rate-limiting`, `caching`, `database-integration`, `api-validation`,
`error-handling`, `system-design` (redirect hot-path reasoning)

## Stretch Goals (optional)

- Add `background-jobs`: a scheduled sweeper that hard-deletes expired
  codes instead of checking expiry on every read.
- Add per-code analytics (referrers, timestamps) via a `message-queues`
  pipeline: redirect handler publishes a click event, a worker consumes
  and aggregates it asynchronously instead of incrementing synchronously.
- Add `authorization` so only the creator can delete their own short URL.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
