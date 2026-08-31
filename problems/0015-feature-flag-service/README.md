# 0015 - Feature Flag Service

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a feature-flag evaluation service: define flags with a default
state plus per-user or percentage-rollout targeting rules, and expose a
fast evaluation endpoint clients call to decide whether a feature is on
for a given user. This is the backend behind LaunchDarkly/Unleash-style
tools — practicing rule evaluation logic and a read-hot endpoint design.

## 2. Functional Requirements

- [ ] Create a flag with a `key`, a default boolean state (`enabled`), and
      a description
- [ ] Add targeting rules to a flag: enable for a specific list of
      `user_id`s, and/or a percentage rollout (e.g. "on for 25% of users",
      deterministic per user — the same user always gets the same result
      for a given flag+percentage)
- [ ] Evaluate a flag for a given user: `GET /flags/{key}/evaluate?user_id=X`
      returns whether it's on, and which rule decided it
- [ ] Bulk-evaluate all flags for a user in one call (typical client SDK
      startup pattern: fetch all flag states once)
- [ ] Update a flag's default state or rules
- [ ] List all flags with their current configuration (admin view)
- [ ] Toggle a flag off entirely (kill switch) regardless of rules

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/flags` | Create a flag | No |
| GET | `/flags` | List all flags | No |
| GET | `/flags/{key}` | Get one flag's config | No |
| PATCH | `/flags/{key}` | Update default state / rules | No |
| POST | `/flags/{key}/kill` | Force-disable regardless of rules | No |
| GET | `/flags/{key}/evaluate` | Evaluate for a user | No |
| GET | `/evaluate` | Bulk-evaluate all flags for a user | No |

## 4. Request / Response Examples

### Create a flag with a percentage rollout

```http
POST /flags
Content-Type: application/json

{
  "key": "new-checkout-flow",
  "description": "New checkout UI",
  "default_enabled": false,
  "rules": {
    "user_ids": ["beta-user-1"],
    "percentage_rollout": 25
  }
}
```

`201 Created`: echoes the flag with a generated `id`.

### Evaluate

```http
GET /flags/new-checkout-flow/evaluate?user_id=u42
```

`200 OK`:
```json
{ "key": "new-checkout-flow", "user_id": "u42", "enabled": true, "reason": "percentage_rollout" }
```
`reason` is one of `default`, `user_id_match`, `percentage_rollout`, `killed`.

### Bulk evaluate

```http
GET /evaluate?user_id=u42
```

`200 OK`:
```json
{ "user_id": "u42", "flags": { "new-checkout-flow": true, "dark-mode": false } }
```

### Kill switch

```http
POST /flags/new-checkout-flow/kill
```

`200 OK`: flag's `enabled` always evaluates `false` for everyone
afterward, with `reason: "killed"`, until un-killed via `PATCH`.

## 5. Constraints

- `key`: unique, `[a-z0-9-]+`, 1-100 chars.
- `percentage_rollout`: 0-100 integer. Must be **deterministic** per
  user+flag — implement via a stable hash of `(flag_key, user_id)` mapped
  into `[0, 100)`, not `random()` (which would give a different result on
  every evaluation for the same user).
- Rule precedence: `killed` > explicit `user_ids` match > percentage
  rollout > `default_enabled`.
- Evaluation must be fast — this endpoint gets called far more often than
  flags are written; avoid unnecessary DB round-trips per evaluation
  (cache flag configs in memory, refreshed on write or via a short TTL).

## 6. Suggested Database Schema

```sql
CREATE TABLE flags (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    key VARCHAR(100) UNIQUE NOT NULL,
    description TEXT,
    default_enabled BOOLEAN NOT NULL DEFAULT false,
    killed BOOLEAN NOT NULL DEFAULT false,
    percentage_rollout INTEGER CHECK (percentage_rollout BETWEEN 0 AND 100),
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE flag_user_overrides (
    flag_id UUID NOT NULL REFERENCES flags(id) ON DELETE CASCADE,
    user_id VARCHAR(100) NOT NULL,
    PRIMARY KEY (flag_id, user_id)
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a flag | 201 |
| 2 | Evaluate with no matching rules | Returns `default_enabled`, `reason: "default"` |
| 3 | Evaluate for a user in `user_ids` | `enabled: true`, `reason: "user_id_match"`, regardless of percentage |
| 4 | Evaluate same user+flag twice under a percentage rollout | Identical result both times (determinism) |
| 5 | Evaluate different users under a 25% rollout across many sample users | Roughly 25% evaluate true (statistical sanity check, not exact) |
| 6 | Kill a flag, then evaluate for a user previously in `user_ids` | `enabled: false`, `reason: "killed"` |
| 7 | Un-kill (PATCH) then evaluate again | Rules apply again as before |
| 8 | Bulk evaluate for a user across 3 flags | 200, all 3 present in the response map |
| 9 | Evaluate an unknown flag key | 404 |
| 10 | Create with duplicate `key` | 409 |

## 8. Difficulty Level

🟡 Intermediate — deterministic hashing for rollout, rule-precedence
logic, and a read-optimized evaluation path go beyond CRUD but don't
require external infra beyond a DB/cache.

## 9. Concepts Practiced

`crud`, `api-validation`, `caching`, `error-handling`,
`system-design` (deterministic rollout, read-path optimization)

## Stretch Goals (optional)

- Add `authorization`: only admin callers may create/update/kill flags;
  evaluation stays open.
- Add flag change history (audit log, same pattern as problem 0012).
- Add `observability`: track evaluation counts per flag per reason, useful
  for verifying rollout percentages in production.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
