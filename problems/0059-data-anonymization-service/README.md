# 0059 - Data Anonymization Service

> Difficulty: 🟡 Intermediate

## 1. Problem Description

A standalone service that anonymizes/pseudonymizes PII in submitted
records: given a record and a set of field rules (mask, hash, redact,
generalize), return a transformed record — reusable by other services
before logging, exporting, or sharing data with third parties (distinct
from 0024, which handles a *user's own* GDPR export/delete lifecycle;
this is a generic transformation utility usable on arbitrary records).

## 2. Functional Requirements

- [ ] Define a reusable anonymization profile: field name → strategy
      (`mask` last N chars, `hash` deterministic, `redact` full removal,
      `generalize` e.g. birthdate → birth year only)
- [ ] Apply a profile to a submitted JSON record, return the transformed record
- [ ] Apply a profile to a batch of records in one call
- [ ] `hash` strategy is deterministic per input value (same input → same
      hash) so joins/analytics on hashed values remain possible, but the
      original value cannot be reversed from the hash without the salt
- [ ] List available profiles

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/profiles` | Create a profile |
| GET | `/profiles` | List profiles |
| POST | `/profiles/{id}/apply` | Apply to one record |
| POST | `/profiles/{id}/apply-batch` | Apply to many records |

## 4. Request / Response Examples

### Profile
```json
{ "name": "logging-safe", "rules": [{ "field": "email", "strategy": "mask", "keep_chars": 2 }, { "field": "ssn", "strategy": "redact" }, { "field": "user_id", "strategy": "hash" }] }
```

### Apply
Input: `{ "email": "alice@example.com", "ssn": "123-45-6789", "user_id": "u1" }`
Output: `{ "email": "al***@example.com", "ssn": "[REDACTED]", "user_id": "a94a8fe5..." }`

## 5. Constraints

- `mask`: keeps first N chars, masks the rest before any `@`/domain (for email-shaped fields) or generically otherwise — document exact masking rule.
- `hash`: HMAC-SHA256 with a server-side secret salt (never exposed in responses); same plaintext + profile always yields the same hash.
- Fields not covered by any rule in the profile pass through unchanged (only listed fields are transformed).
- Unknown/missing fields in the input record: skipped silently, not an error.

## 6. Suggested Database Schema

```sql
CREATE TABLE anonymization_profiles (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, rules JSONB NOT NULL);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a profile | 201 |
| 2 | Apply mask strategy | Correctly masked per documented rule |
| 3 | Apply redact strategy | Field fully replaced with placeholder |
| 4 | Apply hash strategy to the same value twice | Identical hash both times |
| 5 | Apply hash strategy to two different values | Different hashes |
| 6 | Field not in the profile's rules | Passed through unchanged |
| 7 | Batch apply | All records transformed consistently |

## 8. Difficulty Level

🟡 Intermediate — rule-driven transformation engine with cryptographic hashing correctness.

## 9. Concepts Practiced

`api-validation`, `input-sanitization`, `system-design`

## Stretch Goals (optional)

- Add a `generalize` strategy for numeric ranges (e.g. age → age bucket).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
