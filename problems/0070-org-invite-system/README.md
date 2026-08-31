# 0070 - Organization Invite System

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Invite users to join a multi-tenant organization by email, with
role assignment on acceptance, invite expiry, and admin-only invite
management — a common building block for B2B SaaS onboarding, complementary to 0012's tenant-isolation problem.

## 2. Functional Requirements

- [ ] Admin invites a user by email with a role (`member`/`admin`)
- [ ] Generate a single-use invite token, expiring after e.g. 7 days
- [ ] Accept an invite: creates org membership with the assigned role
      (requires the accepting account's email to match the invited email)
- [ ] Revoke a pending invite (admin-only)
- [ ] List pending invites for an org (admin-only)
- [ ] Reject accepting an invite with a mismatched, expired, or already-used token

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/orgs/{id}/invites` | Create invite (admin only) |
| GET | `/orgs/{id}/invites` | List pending invites (admin only) |
| DELETE | `/orgs/{id}/invites/{inviteId}` | Revoke (admin only) |
| POST | `/invites/{token}/accept` | Accept invite |

## 4. Request / Response Examples

### Accept with mismatched email
`403 Forbidden`:
```json
{ "error": { "code": "EMAIL_MISMATCH", "message": "This invite was issued to a different email address", "details": {} } }
```

## 5. Constraints

- Invite creation restricted to org admins (403 for non-admin members).
- Token expiry: 7 days.
- Accepting user's authenticated email must exactly match the invited email — accepting via a different logged-in account is rejected even with a valid token.
- Accepting an already-used token: rejected (single use).

## 6. Suggested Database Schema

```sql
CREATE TABLE org_invites (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), org_id UUID NOT NULL, email VARCHAR(255) NOT NULL, role VARCHAR(20) NOT NULL, token VARCHAR(100) UNIQUE NOT NULL, expires_at TIMESTAMPTZ NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'pending');
CREATE TABLE org_memberships (org_id UUID NOT NULL, user_id VARCHAR(100) NOT NULL, role VARCHAR(20) NOT NULL, PRIMARY KEY (org_id, user_id));
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Admin creates an invite | 201 |
| 2 | Non-admin attempts to create an invite | 403 |
| 3 | Accept with the correct matching account | Membership created with assigned role |
| 4 | Accept with a different account's email | 403 |
| 5 | Accept an expired invite | 400/410 |
| 6 | Accept an already-used invite | 400 |
| 7 | Revoke a pending invite, then attempt to accept it | Rejected |
| 8 | List pending invites as admin | Returns only non-accepted, non-expired invites |

## 8. Difficulty Level

🟡 Intermediate — role-scoped authorization plus token lifecycle and cross-account identity matching.

## 9. Concepts Practiced

`authorization`, `authentication`, `api-validation`, `error-handling`

## Stretch Goals (optional)

- Add bulk invite (CSV of emails) reusing the pattern from problem 0022.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
