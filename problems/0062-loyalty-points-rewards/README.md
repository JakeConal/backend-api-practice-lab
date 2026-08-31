# 0062 - Loyalty Points & Rewards

> Difficulty: 🟡 Intermediate

## 1. Problem Description

A points-based loyalty program: earn points from purchases, redeem
points for rewards, with points expiring after a fixed period (FIFO
expiry — oldest points expire/get spent first), and a tier system that
unlocks based on lifetime points earned.

## 2. Functional Requirements

- [ ] Earn points (from a purchase event, with an expiry date e.g. +12 months)
- [ ] Get a user's current balance (sum of non-expired point lots)
- [ ] Redeem points for a reward (deducts from oldest non-expired lots first — FIFO)
- [ ] Reject redemption if balance insufficient
- [ ] Get a user's tier (based on lifetime points earned, not current balance)
- [ ] Background job expires point lots past their expiry date
- [ ] Get point transaction history (earn/redeem/expire events)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/users/{id}/points/earn` | Earn points |
| POST | `/users/{id}/points/redeem` | Redeem points |
| GET | `/users/{id}/points/balance` | Current balance |
| GET | `/users/{id}/tier` | Current tier |
| GET | `/users/{id}/points/history` | Transaction history |

## 4. Request / Response Examples

### Redeem insufficient balance
`409 Conflict`:
```json
{ "error": { "code": "INSUFFICIENT_POINTS", "message": "Balance 40 is less than requested 100", "details": { "balance": 40, "requested": 100 } } }
```

## 5. Constraints

- Points expire 12 months after earning.
- Redemption FIFO: oldest non-expired lot consumed first, split across
  multiple lots if a single lot doesn't cover the full redemption amount.
- Tiers based on **lifetime earned** points (never decreases even as balance is spent/expires) — e.g. Bronze 0+, Silver 1000+, Gold 5000+.
- Balance calculation must never go negative.

## 6. Suggested Database Schema

```sql
CREATE TABLE point_lots (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), user_id VARCHAR(100) NOT NULL, points INTEGER NOT NULL, remaining INTEGER NOT NULL, earned_at TIMESTAMPTZ NOT NULL DEFAULT now(), expires_at TIMESTAMPTZ NOT NULL);
CREATE TABLE point_transactions (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), user_id VARCHAR(100) NOT NULL, type VARCHAR(20) NOT NULL, points INTEGER NOT NULL, created_at TIMESTAMPTZ NOT NULL DEFAULT now());
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Earn points | 201, balance increases |
| 2 | Redeem within balance | Succeeds, oldest lot consumed first |
| 3 | Redeem exceeding balance | 409 |
| 4 | Redemption spanning two lots | Both lots partially/fully consumed correctly, total matches request |
| 5 | Lot past expiry (simulated) | Background job expires it, balance decreases accordingly |
| 6 | Tier calculation after spending points | Tier stays the same (based on lifetime earned, not current balance) |
| 7 | Transaction history | Shows earn/redeem/expire events in order |

## 8. Difficulty Level

🟡 Intermediate — FIFO lot consumption logic plus time-based expiry as a background process.

## 9. Concepts Practiced

`transactions`, `background-jobs`, `database-integration`, `api-validation`

## Stretch Goals (optional)

- Add bonus point multipliers per tier (Gold members earn 2x points).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
