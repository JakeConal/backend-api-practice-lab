# 0006 - Nested Comment System

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a comment system for a generic "post" resource: comments can reply
to other comments, forming an arbitrarily deep thread. Clients fetch a
post's comments as a nested tree, paginated at the top level. This problem
is about modeling and serving recursive/hierarchical data efficiently
through a flat REST API — a very common real-world shape (Reddit,
Hacker News, YouTube comments).

## 2. Functional Requirements

- [ ] Create a top-level comment on a post
- [ ] Create a reply to an existing comment (nested, arbitrary depth)
- [ ] List a post's comments as a nested tree, paginated by top-level
      comment (replies are not separately paginated — return the full
      subtree under each top-level comment returned on that page)
- [ ] Get a single comment (with its direct reply count, not the full subtree)
- [ ] Edit a comment's body (only original author — use a simple
      `author_id` header/field, no real auth needed for this problem)
- [ ] Soft-delete a comment: body replaced with `"[deleted]"`, replies
      remain visible and still nested correctly
- [ ] Reject replying to a comment that belongs to a different post than
      specified
- [ ] Reject excessively deep nesting (configurable max depth, e.g. 10)

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| GET | `/posts/{postId}/comments` | List top-level comments + nested replies (paginated) | No |
| GET | `/comments/{id}` | Get a single comment | No |
| POST | `/posts/{postId}/comments` | Create a top-level comment or reply | No |
| PATCH | `/comments/{id}` | Edit a comment's body | No |
| DELETE | `/comments/{id}` | Soft-delete a comment | No |

## 4. Request / Response Examples

### Create a top-level comment

```http
POST /posts/7c2f.../comments
Content-Type: application/json

{ "author_id": "user-42", "body": "Great post!" }
```

`201 Created`:
```json
{
  "id": "c1",
  "post_id": "7c2f...",
  "parent_id": null,
  "author_id": "user-42",
  "body": "Great post!",
  "deleted": false,
  "created_at": "2026-08-30T12:00:00Z",
  "updated_at": "2026-08-30T12:00:00Z",
  "reply_count": 0
}
```

### Reply to a comment

```http
POST /posts/7c2f.../comments
Content-Type: application/json

{ "author_id": "user-99", "body": "Agreed!", "parent_id": "c1" }
```

`201 Created`: same shape, `parent_id: "c1"`.

### List comments (nested tree, paginated at top level)

```http
GET /posts/7c2f.../comments?page=1&page_size=20
```

`200 OK`:
```json
{
  "items": [
    {
      "id": "c1",
      "parent_id": null,
      "body": "Great post!",
      "replies": [
        { "id": "c2", "parent_id": "c1", "body": "Agreed!", "replies": [] }
      ]
    }
  ],
  "page": 1,
  "page_size": 20,
  "total": 1
}
```
(`total` counts top-level comments only, not replies.)

### Max depth exceeded

`400 Bad Request`:
```json
{
  "error": {
    "code": "MAX_DEPTH_EXCEEDED",
    "message": "Comment nesting cannot exceed depth 10",
    "details": { "max_depth": 10 }
  }
}
```

## 5. Constraints

- `body`: required, 1-2000 characters (except after soft-delete, where the
  API always returns the literal string `"[deleted]"`).
- Max nesting depth: 10 (configurable). Attempting to reply beyond this
  returns 400.
- A reply's `parent_id` must belong to the same `post_id` in the URL —
  mismatches return 400.
- Soft-deleted comments keep their position in the tree (their replies
  remain visible and correctly nested); only `body` and an internal
  `deleted` flag change.
- No real auth: `author_id` is a plain string field/header; only exact
  `author_id` match is required to edit/delete (simulate ownership, not
  security).

## 6. Suggested Database Schema

```sql
CREATE TABLE comments (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    post_id UUID NOT NULL,
    parent_id UUID REFERENCES comments(id),
    author_id VARCHAR(100) NOT NULL,
    body VARCHAR(2000) NOT NULL,
    deleted BOOLEAN NOT NULL DEFAULT false,
    depth INTEGER NOT NULL DEFAULT 0,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE INDEX idx_comments_post_id ON comments(post_id, parent_id);
```
Storing `depth` denormalized (computed at insert time from the parent's
depth) makes the max-depth check and tree assembly cheap — avoids a
recursive query on every write.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create top-level comment | 201, `parent_id: null` |
| 2 | Reply to an existing comment | 201, correct `parent_id`, nested under parent in list response |
| 3 | Reply with `parent_id` from a different post | 400 |
| 4 | Reply at max depth | 400, `MAX_DEPTH_EXCEEDED` |
| 5 | List comments for a post with no comments | 200, `items: []`, `total: 0` |
| 6 | List comments — top-level pagination | page 2 returns the next slice of top-level threads, each with full nested replies |
| 7 | Get single comment | 200, includes `reply_count` |
| 8 | Edit comment as original author | 200, `body` updated, `updated_at` bumped |
| 9 | Edit comment as different author | 403 |
| 10 | Soft-delete a comment with replies | 200/204, comment `body` becomes `"[deleted]"`, replies still appear nested |
| 11 | Delete unknown comment id | 404 |

## 8. Difficulty Level

🟡 Intermediate — recursive data modeling, tree assembly from flat
storage, and depth-limited validation push this past beginner CRUD, but
there's no auth/external infra required.

## 9. Concepts Practiced

`rest-fundamentals`, `crud`, `pagination`, `api-validation`,
`error-handling`, `database-integration`

## Stretch Goals (optional)

- Add `filtering-sorting`: sort top-level threads by newest or most-replied.
- Add `caching` for a post's fully-assembled comment tree, invalidated on
  any write to that post's comments.
- Add cursor-based pagination for very large threads (`system-design`
  discussion: offset pagination degrades on deep pages).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
