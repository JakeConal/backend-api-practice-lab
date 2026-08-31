# 0024 - GDPR Data Export & Deletion

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build the "right to access" and "right to be forgotten" endpoints every
GDPR/CCPA-compliant product needs: a user can request a full export of
their data (async job, downloadable archive) and request account deletion
(which must cascade correctly, anonymizing/removing personal data while
preserving what's legally/functionally required, e.g. financial records
kept for accounting).

## 2. Functional Requirements

- [ ] `POST /users/{id}/export-requests` starts an async export job
      bundling that user's data across multiple tables into a downloadable
      archive (JSON files zipped, or similar)
- [ ] Poll export status; download once ready
- [ ] `POST /users/{id}/deletion-requests` starts an async deletion job:
      personal fields (name, email, address) are irreversibly scrubbed;
      records that must legally persist (e.g. an `orders` row for
      accounting) are anonymized (user reference replaced with a
      "deleted user" placeholder) rather than deleted outright
- [ ] Deletion is a two-step confirm flow: request → confirmation email
      style token → confirm — to prevent accidental/malicious triggering
- [ ] After deletion completes, the account can no longer log in, and a
      repeat export/deletion request for that id returns 404 (account
      genuinely gone from the user's perspective)
- [ ] List a user's pending/past export and deletion requests (admin/audit view)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/users/{id}/export-requests` | Start a data export |
| GET | `/export-requests/{id}` | Poll export status |
| GET | `/export-requests/{id}/download` | Download the completed export archive |
| POST | `/users/{id}/deletion-requests` | Start account deletion (issues a confirmation token) |
| POST | `/deletion-requests/{id}/confirm` | Confirm deletion with the token |
| GET | `/users/{id}/requests` | List a user's export/deletion request history |

## 4. Request / Response Examples

### Start export

`202 Accepted`:
```json
{ "id": "exp_1", "user_id": "u1", "status": "processing", "requested_at": "2026-08-30T12:00:00Z" }
```

### Start deletion

`202 Accepted`:
```json
{ "id": "del_1", "user_id": "u1", "status": "pending_confirmation", "confirm_token": "tok_abc" }
```
(In a real system the token would be emailed, not returned in the API
response — for this practice problem returning it directly is acceptable
so it can be tested without an email service.)

### Confirm deletion

`200 OK`:
```json
{ "id": "del_1", "status": "completed", "completed_at": "2026-08-30T12:05:00Z" }
```

## 5. Constraints

- Deletion without confirmation must not scrub any data — only the
  confirm step performs the irreversible action.
- Confirmation token: single-use, expires after e.g. 24h.
- Anonymization, not hard-delete, for records required to persist (order
  history) — replace personal fields with a placeholder, keep
  non-personal aggregate data (amounts, dates) intact.
- Export archive must include, at minimum, the user's profile and their
  own content records (reuse whatever domain entities exist in your
  broader project, or seed simple fixtures for this problem alone).

## 6. Suggested Database Schema

```sql
CREATE TABLE export_requests (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(), user_id UUID NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'processing', file_path TEXT,
    requested_at TIMESTAMPTZ NOT NULL DEFAULT now(), completed_at TIMESTAMPTZ
);
CREATE TABLE deletion_requests (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(), user_id UUID NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'pending_confirmation',
    confirm_token VARCHAR(100), token_expires_at TIMESTAMPTZ,
    requested_at TIMESTAMPTZ NOT NULL DEFAULT now(), completed_at TIMESTAMPTZ
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Start export, poll to completion, download | Archive downloads with expected content |
| 2 | Start deletion (unconfirmed) | User's data unchanged |
| 3 | Confirm with valid token | Personal fields scrubbed; login for that user now fails |
| 4 | Confirm with expired/wrong token | 400/401, no scrubbing occurs |
| 5 | Confirm twice (replay) | Second confirm rejected (token already consumed) |
| 6 | Related records requiring retention (e.g. orders) after deletion | Anonymized (placeholder), not deleted, non-personal fields intact |
| 7 | Export/deletion request for an already-deleted user | 404 |

## 8. Difficulty Level

🟡 Intermediate — async job pattern (reused concept) plus careful
two-step confirmation and anonymize-vs-delete data modeling.

## 9. Concepts Practiced

`background-jobs`, `authorization`, `database-integration`,
`error-handling`, `api-validation`

## Stretch Goals (optional)

- Add rate-limiting on deletion requests per account.
- Add an audit log of who/when triggered each request (reuse 0012's pattern).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
