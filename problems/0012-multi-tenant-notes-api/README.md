# 0012 - Multi-Tenant Notes API

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a notes-taking API where every resource belongs to a "tenant"
(organization), and no tenant can ever see or modify another tenant's
data — even via a guessed/enumerated ID. Adds soft-delete with an audit
log of who changed what and when. This problem is about strict data
isolation and change tracking, two things that show up in almost every
real B2B SaaS backend.

## 2. Functional Requirements

- [ ] Every request identifies its tenant (via `X-Tenant-Id` header, no
      real auth needed for this problem)
- [ ] Create/list/get/update/soft-delete a note, scoped to the requesting
      tenant only
- [ ] Requests for a note belonging to a different tenant return 404 (not
      403 — never confirm the resource exists at all to the wrong tenant)
- [ ] Soft-delete: note is hidden from normal list/get but preserved in
      storage; a separate endpoint can restore it
- [ ] Every create/update/delete writes an audit log entry: who
      (tenant + optional `X-User-Id`), what changed, when
- [ ] List a note's own audit history
- [ ] List/search notes by title substring, scoped to tenant

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/notes` | Create a note | No (tenant via header) |
| GET | `/notes` | List tenant's notes (paginated, optional `q` search) | No |
| GET | `/notes/{id}` | Get one note | No |
| PATCH | `/notes/{id}` | Update a note | No |
| DELETE | `/notes/{id}` | Soft-delete a note | No |
| POST | `/notes/{id}/restore` | Restore a soft-deleted note | No |
| GET | `/notes/{id}/audit-log` | List audit entries for a note | No |

## 4. Request / Response Examples

### Create a note

```http
POST /notes
X-Tenant-Id: tenant-a
X-User-Id: user-1
Content-Type: application/json

{ "title": "Meeting notes", "body": "Discussed Q3 roadmap" }
```

`201 Created`:
```json
{
  "id": "note_1",
  "tenant_id": "tenant-a",
  "title": "Meeting notes",
  "body": "Discussed Q3 roadmap",
  "deleted": false,
  "created_at": "2026-08-30T12:00:00Z",
  "updated_at": "2026-08-30T12:00:00Z"
}
```

### Cross-tenant access attempt

```http
GET /notes/note_1
X-Tenant-Id: tenant-b
```

`404 Not Found` — identical response shape to a genuinely nonexistent id,
never reveals that `note_1` exists under a different tenant.

### Audit log entry

```json
{
  "id": "audit_1",
  "note_id": "note_1",
  "tenant_id": "tenant-a",
  "user_id": "user-1",
  "action": "created",
  "changes": { "title": "Meeting notes", "body": "Discussed Q3 roadmap" },
  "at": "2026-08-30T12:00:00Z"
}
```

## 5. Constraints

- `X-Tenant-Id` is required on every request; missing it is a 400, not a
  default/global scope.
- `title`: required, 1-200 chars. `body`: optional, up to 10000 chars.
- Cross-tenant access must be indistinguishable from "not found" — this is
  the core correctness property tested here.
- Audit log entries are append-only — never updated or deleted, even when
  the note itself is deleted.
- Soft-deleted notes are excluded from `GET /notes` and `GET /notes/{id}`
  by default (both should treat them as not-found) but the audit log
  endpoint still works for a soft-deleted note's id.

## 6. Suggested Database Schema

```sql
CREATE TABLE notes (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    tenant_id VARCHAR(100) NOT NULL,
    title VARCHAR(200) NOT NULL,
    body VARCHAR(10000),
    deleted BOOLEAN NOT NULL DEFAULT false,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE INDEX idx_notes_tenant ON notes(tenant_id, deleted);

CREATE TABLE note_audit_log (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    note_id UUID NOT NULL REFERENCES notes(id),
    tenant_id VARCHAR(100) NOT NULL,
    user_id VARCHAR(100),
    action VARCHAR(20) NOT NULL, -- created|updated|deleted|restored
    changes JSONB,
    at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a note for tenant-a | 201, `tenant_id: "tenant-a"` |
| 2 | Missing `X-Tenant-Id` header | 400 |
| 3 | Get own note | 200 |
| 4 | Get another tenant's note by its real id | 404, same shape as a genuinely unknown id |
| 5 | List notes only returns the requesting tenant's notes | Confirmed against a fixture with 2+ tenants |
| 6 | Update own note | 200, audit log gains an `updated` entry with the diff |
| 7 | Update another tenant's note | 404 |
| 8 | Soft-delete a note | 204/200, subsequent GET returns 404 |
| 9 | Restore a soft-deleted note | 200, subsequent GET returns 200 again |
| 10 | Audit log lists all actions in order | Includes `created`, `updated`, `deleted`, `restored` entries as applicable |
| 11 | Search notes by title substring | 200, only matching + own-tenant notes returned |

## 8. Difficulty Level

🟡 Intermediate — real DB with tenant-scoped queries on every path, plus
an append-only audit trail; the correctness bar (404 not 403 across
tenants) requires care but no external infra beyond a DB.

## 9. Concepts Practiced

`crud`, `database-integration`, `api-validation`, `error-handling`,
`authorization` (tenant isolation), `observability` (audit trail)

## Stretch Goals (optional)

- Add real `authentication`: JWT carrying `tenant_id` + `user_id` claims
  instead of trusting headers.
- Add `caching` for list/search results, tenant-scoped cache keys,
  invalidated on writes.
- Add `full-text-search` via a proper index instead of a `LIKE` substring
  search.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
