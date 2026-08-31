# 0048 - Fraud-Resistant Voting System

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a voting system resistant to basic ballot-stuffing: one vote per
verified identity per poll, votes are anonymized after casting (the
tally can't be traced back to who voted for what), and a public
tamper-evident tally uses a hash chain so any retroactive vote tampering
is detectable.

## 2. Functional Requirements

- [ ] Create a poll with candidates/options
- [ ] Cast a vote: requires a one-time voting token (issued out-of-band,
      simulated via a pre-seeded token list for this problem) — consumed
      on use
- [ ] Votes are stored anonymized: no stored link between voter identity
      and their chosen option after casting
- [ ] Each cast vote extends a hash chain (`hash(prev_hash + vote_data)`)
      so the tally's integrity can be verified end-to-end
- [ ] Get current tally (counts per option)
- [ ] Verify tally integrity: recompute the hash chain from stored votes
      and confirm it matches the stored chain head

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/polls` | Create a poll |
| POST | `/polls/{id}/vote` | Cast a vote with a one-time token |
| GET | `/polls/{id}/tally` | Current tally |
| GET | `/polls/{id}/verify` | Verify hash chain integrity |

## 4. Request / Response Examples

### Vote
```json
{ "token": "vt_abc123", "option_id": "opt_a" }
```
`409 Conflict` if token already used:
```json
{ "error": { "code": "TOKEN_ALREADY_USED", "message": "This voting token has already been used", "details": {} } }
```

### Verify
```json
{ "valid": true, "chain_length": 142, "computed_head": "a1b2...", "stored_head": "a1b2..." }
```

## 5. Constraints

- Each token usable exactly once; consumed atomically with vote insertion
  (no race allowing double-spend of one token).
- The vote record stored must NOT retain the token→option link once
  processed — verify by inspecting what's actually persisted (token
  marked used in a separate table; the vote record itself has no voter
  reference at all).
- Hash chain: `chain[i] = sha256(chain[i-1] + option_id + timestamp)`, `chain[0] = sha256("genesis")`.

## 6. Suggested Database Schema

```sql
CREATE TABLE polls (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), question TEXT NOT NULL);
CREATE TABLE poll_tokens (token VARCHAR(100) PRIMARY KEY, poll_id UUID NOT NULL, used BOOLEAN NOT NULL DEFAULT false);
CREATE TABLE votes (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), poll_id UUID NOT NULL, option_id UUID NOT NULL, chain_hash VARCHAR(64) NOT NULL, seq INTEGER NOT NULL, cast_at TIMESTAMPTZ NOT NULL DEFAULT now());
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Cast with a fresh valid token | 201, chain extended |
| 2 | Reuse the same token | 409, no second vote counted |
| 3 | Two concurrent votes with the same token | Exactly one succeeds |
| 4 | Tally after several votes | Correct counts per option |
| 5 | Verify integrity on an untampered chain | `valid: true` |
| 6 | Verify integrity after manually corrupting a stored vote row (test-only tampering) | `valid: false` |
| 7 | Vote with an unknown/invalid token | 401/404 |

## 8. Difficulty Level

🟠 Advanced — atomic token consumption plus a genuine tamper-evident hash chain, not just a checksum.

## 9. Concepts Practiced

`transactions`, `error-handling`, `api-validation`, `system-design`

## Stretch Goals (optional)

- Publish the hash chain externally (or to an append-only log) so verification doesn't rely solely on trusting your own DB.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
