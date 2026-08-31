# 0040 - Collaborative Document with Optimistic Locking

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a simple shared-document API (think a single Google-Docs-style text
field, not full OT/CRDT) where concurrent editors must not silently
clobber each other's changes. Implement optimistic concurrency control:
every document has a `version` number; a client must include the version
it last read when saving, and a save is rejected with 409 if the document
has moved on since — the client then re-fetches and can retry.

## 2. Functional Requirements

- [ ] Create a document (starts at `version: 1`)
- [ ] Get a document (returns current `content` + `version`)
- [ ] Update a document: client must pass the `version` it based its edit
      on (`If-Match`-style header, or a body field — document your
      choice); on success, `version` increments
- [ ] If the passed version doesn't match the current version, reject
      with 409 and return the current version + content so the client can
      re-merge/retry
- [ ] List a document's edit history (each successful update recorded)
- [ ] Concurrent update attempts based on the same starting version: only
      one succeeds, the other gets 409 — never a silent lost update

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/documents` | Create a document |
| GET | `/documents/{id}` | Get current content + version |
| PUT | `/documents/{id}` | Update (optimistic lock via version) |
| GET | `/documents/{id}/history` | List edit history (paginated) |

## 4. Request / Response Examples

### Get

`200 OK`:
```json
{ "id": "doc1", "content": "Hello world", "version": 3 }
```

### Update (success)

```http
PUT /documents/doc1
{ "content": "Hello world!", "expected_version": 3 }
```
`200 OK`:
```json
{ "id": "doc1", "content": "Hello world!", "version": 4 }
```

### Update (stale version — conflict)

```http
PUT /documents/doc1
{ "content": "Hi there", "expected_version": 3 }
```
(But the document is already at version 4 from another editor's save.)

`409 Conflict`:
```json
{
  "error": {
    "code": "VERSION_CONFLICT",
    "message": "Document has been updated since your last read",
    "details": { "expected_version": 3, "current_version": 4, "current_content": "Hello world!" }
  }
}
```

## 5. Constraints

- `expected_version`: required on every update; missing it is a 400, not
  treated as "force overwrite."
- Version comparison + increment must be atomic — the classic
  read-check-write race (two updates both reading version 3, both passing
  the check, one silently overwriting the other) is the exact bug this
  problem exists to prevent; use a DB-level atomic
  `UPDATE ... WHERE version = $expected` and check rows-affected.
- History records every successful update (not rejected attempts), with
  enough detail to show what changed and when.

## 6. Suggested Database Schema

```sql
CREATE TABLE documents (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), content TEXT NOT NULL DEFAULT '', version INTEGER NOT NULL DEFAULT 1);
CREATE TABLE document_history (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(), document_id UUID NOT NULL REFERENCES documents(id),
    content TEXT NOT NULL, version INTEGER NOT NULL, edited_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```
The atomic update:
```sql
UPDATE documents SET content = $new_content, version = version + 1
WHERE id = $id AND version = $expected_version
RETURNING *;
-- 0 rows updated => version conflict, return 409 with current state
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a document | 201, `version: 1` |
| 2 | Update with the correct current version | 200, `version` incremented |
| 3 | Update with a stale version | 409, response includes current version + content |
| 4 | Update without `expected_version` | 400 |
| 5 | **Concurrent updates**: two requests both based on version N fired simultaneously | Exactly one succeeds (moves to N+1); the other gets 409 — verified under actual concurrent load |
| 6 | Get history after several updates | Ordered list of all successful edits with their versions |
| 7 | Retry after a 409: re-fetch, then update with the new version | Succeeds |

## 8. Difficulty Level

🟡 Intermediate — optimistic concurrency control is a focused, well-known
pattern; the correctness bar (test case 5) requires genuine atomicity but
no distributed coordination beyond a single DB.

## 9. Concepts Practiced

`transactions`, `database-integration`, `api-validation`,
`error-handling`, `system-design` (optimistic vs pessimistic locking)

## Stretch Goals (optional)

- Add a real three-way merge/diff instead of reject-and-retry.
- Compare against a pessimistic-locking implementation (explicit lock/unlock
  endpoints) and document the tradeoffs.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
