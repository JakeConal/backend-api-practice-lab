# 0038 - Content Moderation Queue

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a content moderation pipeline: user-submitted content (e.g.
comments) is automatically screened by a simple rule-based filter on
submission; flagged content goes into a moderation queue for human
review (approve/reject), while clean content publishes immediately.
Combines synchronous rule-based filtering with an async human-review
queue.

## 2. Functional Requirements

- [ ] Submit content: run it through a simple filter (a banned-word list,
      or excessive-caps/length heuristics — keep it simple and
      deterministic) synchronously at submission time
- [ ] Clean content publishes immediately (`status: published`)
- [ ] Flagged content goes to `pending_review` and does **not** appear in
      any public listing until a moderator acts on it
- [ ] Moderator: list the pending-review queue (paginated, oldest first)
- [ ] Moderator: approve (publishes) or reject (stays hidden, marked
      `rejected`) a queued item, with an optional reason
- [ ] Get a submitter's own content including their pending/rejected items
      (they can see their own moderation state; the public cannot)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/content` | Submit content (auto-filtered) |
| GET | `/content` | Public listing (published only) |
| GET | `/moderation/queue` | Pending-review queue (moderator view, paginated) |
| POST | `/moderation/{id}/approve` | Approve a queued item |
| POST | `/moderation/{id}/reject` | Reject a queued item |
| GET | `/users/{id}/content` | A user's own content, all statuses |

## 4. Request / Response Examples

### Submit clean content

`201 Created`:
```json
{ "id": "c1", "author_id": "u1", "body": "Nice article!", "status": "published" }
```

### Submit flagged content

`201 Created`:
```json
{ "id": "c2", "author_id": "u1", "body": "...flagged text...", "status": "pending_review", "flag_reason": "banned_word_match" }
```
(Still 201 — submission itself succeeded; `status` communicates the
moderation outcome.)

### Approve

`200 OK`:
```json
{ "id": "c2", "status": "published" }
```

### Reject

```http
POST /moderation/c2/reject
{ "reason": "spam" }
```
`200 OK`:
```json
{ "id": "c2", "status": "rejected", "reject_reason": "spam" }
```

## 5. Constraints

- Filter is deterministic and simple (fixed banned-word list is
  sufficient) — the point of this problem is the pipeline/state machine,
  not building a real ML moderation model.
- `GET /content` (public) never returns `pending_review` or `rejected`
  items, even if requested with pagination that would otherwise include them.
- Once approved/rejected, an item cannot be re-submitted to the queue
  (terminal states) — approve/reject on an already-decided item is 409.

## 6. Suggested Database Schema

```sql
CREATE TABLE content (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(), author_id VARCHAR(100) NOT NULL, body TEXT NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'published', -- published|pending_review|rejected
    flag_reason VARCHAR(100), reject_reason VARCHAR(200),
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Submit clean content | 201, `status: "published"`, appears in public listing |
| 2 | Submit content matching a banned word | 201, `status: "pending_review"`, absent from public listing |
| 3 | Moderator lists the queue | Contains only `pending_review` items |
| 4 | Approve a queued item | `status: "published"`, now appears publicly |
| 5 | Reject a queued item | `status: "rejected"`, never appears publicly |
| 6 | Approve/reject an already-decided item | 409 |
| 7 | Author views their own content | Sees all statuses including pending/rejected; a different user's public listing does not |

## 8. Difficulty Level

🟡 Intermediate — a real content state machine plus visibility rules
(public vs owner vs moderator views), no external ML/infra required.

## 9. Concepts Practiced

`crud`, `authorization`, `api-validation`, `error-handling`,
`database-integration`

## Stretch Goals (optional)

- Add `background-jobs`: async re-scan of published content against an
  updated filter list.
- Add moderator action audit log (reuse 0012's pattern).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
