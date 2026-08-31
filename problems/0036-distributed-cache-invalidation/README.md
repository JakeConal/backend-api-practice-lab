# 0036 - Distributed Cache Invalidation

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a product catalog (read-heavy, reuse the shape from problem 0003)
fronted by a cache, where writes on one server instance correctly
invalidate the cache on **every** instance — not just the one that
handled the write. A local in-process cache alone breaks under multiple
instances (stale reads on the instances that didn't handle the write);
this problem requires a pub/sub invalidation broadcast (Redis Pub/Sub or
similar) so all instances agree.

## 2. Functional Requirements

- [ ] `GET /products/{id}` reads through a local in-memory cache
      (populate on miss, TTL-based expiry as a fallback safety net)
- [ ] `PUT /products/{id}` updates the DB and publishes an invalidation
      message on a shared pub/sub channel
- [ ] Every server instance subscribed to that channel evicts the given
      key from its own local cache upon receiving the message — including
      instances that did **not** handle the original write
- [ ] `GET /cache/stats` (per instance) exposes hit/miss counts and
      current cache size, for verifying behavior in tests
- [ ] Document, in your implementation's README, how you verified
      cross-instance invalidation (same requirement pattern as problems
      0008/0020: run multiple instances, or clearly reason through it if
      that's impractical locally)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/products/{id}` | Get a product (cached) |
| PUT | `/products/{id}` | Update a product (invalidates cache everywhere) |
| GET | `/cache/stats` | Per-instance cache stats |

## 4. Request / Response Examples

### Get (cache hit)

`200 OK`: normal product body + response header `X-Cache: HIT` (or `MISS`).

### Update

`200 OK`: updated product, and every instance's `X-Cache` for that id
becomes `MISS` on their next read (repopulating from the fresh DB value).

### Stats

```json
{ "instance_id": "srv-a", "hits": 142, "misses": 8, "size": 37 }
```

## 5. Constraints

- Local cache TTL: a safety-net fallback (e.g. 5 min) — the pub/sub
  invalidation should make the correct value visible far sooner than TTL
  expiry, and this must be demonstrated, not just implemented.
- Invalidation messages carry the product `id`, not the new value — every
  instance re-fetches from the DB on next read rather than trusting a
  value embedded in the pub/sub message (avoids stale-value races if
  message delivery reorders).
- `X-Cache: HIT`/`MISS` header must be accurate — used as the test oracle
  for whether caching is actually working as designed.

## 6. Suggested Database Schema

```sql
CREATE TABLE products (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, price NUMERIC(10,2) NOT NULL);
```
Pub/sub channel: `cache-invalidation:products`, message body `{"id": "..."}`.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | First GET for a product | `X-Cache: MISS`, subsequent GETs `HIT` |
| 2 | PUT to update it | 200, DB reflects new value |
| 3 | GET on the same instance right after PUT | `X-Cache: MISS` (freshly repopulated), correct new value |
| 4 | **Cross-instance**: PUT via instance A, then GET via instance B (which had cached the old value) | Instance B returns the *new* value, not the stale cached one — this is the core exercise |
| 5 | Cache stats reflect hit/miss counts accurately | Verified against the sequence of calls made |
| 6 | Entry expires via TTL with no explicit invalidation | Next read is a MISS and repopulates correctly |

## 8. Difficulty Level

🟠 Advanced — correct cache coherence across multiple processes via
pub/sub is a genuine distributed-systems concern, verified by an explicit
cross-instance test.

## 9. Concepts Practiced

`caching`, `message-queues` (pub/sub), `database-integration`,
`system-design`, `observability`

## Stretch Goals (optional)

- Add cache warming on startup.
- Compare against a "dumb" TTL-only approach and measure stale-read window.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
