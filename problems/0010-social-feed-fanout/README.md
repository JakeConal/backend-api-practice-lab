# 0010 - Social Feed Fan-out

> Difficulty: 🔴 Expert / System Design

## 1. Problem Description

Build a simplified social feed: users follow other users, post short text
updates, and view a home feed aggregating posts from everyone they follow,
ordered newest-first. The implementation requirement is functional CRUD +
follow graph + feed assembly — but the **core exercise** is that you must
implement feed assembly using **both** the fan-out-on-write and
fan-out-on-read strategies (even if only one is the "real" implementation
and the other is a documented alternate code path/branch), and explicitly
write up the tradeoff in your own words, grounded in your implementation.

## 2. Functional Requirements

- [ ] Create a user (no real auth needed — trust a `user_id` header/field)
- [ ] Follow / unfollow another user
- [ ] Create a post (short text, e.g. max 500 chars)
- [ ] Get a user's home feed: posts from everyone they follow, paginated,
      newest first
- [ ] Get a user's own posts (profile view)
- [ ] Implement feed assembly via **fan-out-on-read**: at read time, query
      all followees' recent posts and merge-sort them
- [ ] Implement feed assembly via **fan-out-on-write**: at post-creation
      time, push the new post into every follower's precomputed feed
      (e.g. a per-user feed table/list), so reads are just "fetch my
      precomputed feed"
- [ ] Document, in your implementation's own README, which one you made
      the "live" default and why, including how each behaves as follower
      count grows (the classic "celebrity problem")

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/users` | Create a user | No |
| POST | `/users/{id}/follow` | Follow a user | No (acting user via header/body) |
| DELETE | `/users/{id}/follow` | Unfollow a user | No |
| POST | `/posts` | Create a post | No (author via header/body) |
| GET | `/users/{id}/posts` | Get a user's own posts (paginated) | No |
| GET | `/users/{id}/feed` | Get a user's home feed (paginated, newest first) | No |

## 4. Request / Response Examples

### Follow a user

```http
POST /users/u2/follow
Content-Type: application/json

{ "follower_id": "u1" }
```

`204 No Content`

### Create a post

```http
POST /posts
Content-Type: application/json

{ "author_id": "u2", "body": "Hello world!" }
```

`201 Created`:
```json
{ "id": "p1", "author_id": "u2", "body": "Hello world!", "created_at": "2026-08-30T12:00:00Z" }
```

### Get home feed

```http
GET /users/u1/feed?page=1&page_size=20
```

`200 OK`:
```json
{
  "items": [
    { "id": "p1", "author_id": "u2", "body": "Hello world!", "created_at": "2026-08-30T12:00:00Z" }
  ],
  "page": 1,
  "page_size": 20,
  "total": 1
}
```
(`total` may be approximate/omitted for the fan-out-on-write path if
maintaining an exact count is expensive — document your choice.)

## 5. Constraints

- `body`: required, 1-500 characters.
- Following yourself is rejected (400).
- Following someone you already follow is a no-op (idempotent 204, not an
  error).
- Feed pagination: newest-first, offset-based is acceptable for this
  problem (cursor-based is a stretch goal).
- No auth: acting-user ids passed explicitly in the request (header or
  body field) rather than derived from a session/token.

## 6. Suggested Database Schema

```sql
CREATE TABLE users (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    handle VARCHAR(50) UNIQUE NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE follows (
    follower_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    followee_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    PRIMARY KEY (follower_id, followee_id)
);

CREATE TABLE posts (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    author_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    body VARCHAR(500) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX idx_posts_author_created ON posts(author_id, created_at DESC);

-- Only needed for the fan-out-on-write path:
CREATE TABLE feed_entries (
    user_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
    post_id UUID NOT NULL REFERENCES posts(id) ON DELETE CASCADE,
    created_at TIMESTAMPTZ NOT NULL,
    PRIMARY KEY (user_id, post_id)
);
CREATE INDEX idx_feed_entries_user_created ON feed_entries(user_id, created_at DESC);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create user | 201 |
| 2 | Follow another user | 204 |
| 3 | Follow the same user twice | 204 both times, no duplicate entry, no error |
| 4 | Follow self | 400 |
| 5 | Unfollow | 204, subsequent feed no longer includes that user's future posts |
| 6 | Post as a followed user, then check follower's feed | New post appears in the follower's feed |
| 7 | Post as a user nobody follows | Post does not appear in anyone else's feed |
| 8 | Feed pagination | Page 2 returns the correct next slice, newest-first ordering preserved |
| 9 | User with zero follows | Feed returns `items: []`, `total: 0` |
| 10 | Fan-out-on-write vs fan-out-on-read consistency check | For the same follow graph and post set, both assembly strategies return the same set of posts (order/pagination may differ in approach but content must match) |
| 11 | "Celebrity" scenario: one user with many followers posts once | Fan-out-on-write path: verify (or at least reason about, in your README) the write cost scaling with follower count; fan-out-on-read path: verify read cost scaling with followee count |

## 8. Difficulty Level

🔴 Expert / System Design — requires implementing and comparing two
architecturally different feed-assembly strategies for the same data
model, and reasoning explicitly about scaling tradeoffs (the classic
"celebrity problem" in feed systems), matching the Expert rubric in
`docs/difficulty-levels.md`.

## 9. Concepts Practiced

`system-design`, `database-integration`, `pagination`,
`api-validation`, `event-driven` (fan-out-on-write is effectively a
synchronous event push)

## Stretch Goals (optional)

- Make fan-out-on-write asynchronous via `background-jobs` /
  `message-queues` instead of pushing to followers' feeds inline during
  the post-creation request.
- Add `caching`: cache a user's assembled feed page with a short TTL,
  invalidated (or left to expire) on new posts from followees.
- Add cursor-based feed pagination and compare against the offset-based
  baseline under concurrent inserts.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
