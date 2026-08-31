# 0052 - Referral Program Tracking

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Track referral links/codes, attribute new signups to the referrer, and
award credits once the referred user completes a qualifying action
(e.g. first purchase) — with fraud guards against self-referral and
duplicate attribution.

## 2. Functional Requirements

- [ ] Generate a unique referral code for a user
- [ ] Record a signup with a referral code (attribution)
- [ ] Reject self-referral (referral code belongs to the same user signing up)
- [ ] Mark a referred user's qualifying action as complete → credits awarded to referrer
- [ ] Get a user's referral stats: total referred, pending, completed, credits earned
- [ ] Prevent double-crediting if the qualifying action is reported twice

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/users/{id}/referral-code` | Generate/get referral code |
| POST | `/signups` | Record a signup with optional referral code |
| POST | `/users/{id}/qualifying-action` | Report qualifying action completed |
| GET | `/users/{id}/referral-stats` | Referral stats |

## 4. Request / Response Examples

### Signup with referral
```json
{ "user_id": "u2", "referral_code": "REF-ABC123" }
```
`400` on self-referral:
```json
{ "error": { "code": "SELF_REFERRAL", "message": "Cannot use your own referral code", "details": {} } }
```

### Stats
```json
{ "user_id": "u1", "total_referred": 5, "pending": 2, "completed": 3, "credits_earned": 30.00 }
```

## 5. Constraints

- Self-referral check: referral code's owner == signing-up user → 400.
- Qualifying action reported twice for the same referred user: second call is a no-op (idempotent), no double credit.
- Credit amount per completed referral: fixed config value (e.g. $10), document as a constant.

## 6. Suggested Database Schema

```sql
CREATE TABLE referral_codes (user_id VARCHAR(100) PRIMARY KEY, code VARCHAR(20) UNIQUE NOT NULL);
CREATE TABLE referrals (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), referrer_id VARCHAR(100) NOT NULL, referred_user_id VARCHAR(100) UNIQUE NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'pending', credited BOOLEAN NOT NULL DEFAULT false);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Generate a referral code | 201, unique code |
| 2 | Signup with a valid referral code | 201, attribution recorded as pending |
| 3 | Signup with own referral code | 400 |
| 4 | Signup with no referral code | 201, no attribution (not an error) |
| 5 | Report qualifying action | Referral marked completed, referrer credited |
| 6 | Report qualifying action twice | Credited only once |
| 7 | Stats reflect pending vs completed correctly | Matches fixture data |

## 8. Difficulty Level

🟡 Intermediate — attribution logic with idempotent crediting and a fraud guard.

## 9. Concepts Practiced

`api-validation`, `idempotency`, `database-integration`, `error-handling`

## Stretch Goals (optional)

- Tiered rewards (bonus credits after N successful referrals).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
