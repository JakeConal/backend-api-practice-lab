# 0051 - Coupon & Discount Engine

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Apply discount codes to a cart total with layered rule types (percentage,
fixed amount, buy-X-get-Y, min-spend threshold) and stacking rules
(which codes can combine, which are mutually exclusive).

## 2. Functional Requirements

- [ ] Create a coupon: code, type (percent/fixed/bogo), value, min spend,
      stackable flag, expiry, usage limit
- [ ] Apply one or more coupon codes to a cart, compute the final total
- [ ] Reject invalid/expired/exhausted/non-stackable-combo codes with a
      specific reason per code
- [ ] Track redemption count per coupon (enforce usage limit)
- [ ] Get a coupon's current validity/remaining uses

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/coupons` | Create a coupon |
| GET | `/coupons/{code}` | Get validity/remaining uses |
| POST | `/carts/{id}/apply-coupons` | Apply codes, compute total |

## 4. Request / Response Examples

### Apply
```json
{ "codes": ["SAVE10", "FREESHIP"] }
```
```json
{ "subtotal": 100.00, "discounts": [{ "code": "SAVE10", "amount": 10.00 }], "rejected": [{ "code": "FREESHIP", "reason": "NOT_STACKABLE_WITH_SAVE10" }], "total": 90.00 }
```

## 5. Constraints

- Percentage discounts apply to subtotal, not to an already-discounted total (document order-of-operations explicitly).
- A coupon below its `min_spend` threshold: rejected with `MIN_SPEND_NOT_MET`.
- Usage limit check + redemption increment must be atomic (no over-redemption under concurrent use).
- Non-stackable coupons combined with any other coupon: all but the first valid one rejected.

## 6. Suggested Database Schema

```sql
CREATE TABLE coupons (code VARCHAR(50) PRIMARY KEY, type VARCHAR(20) NOT NULL, value NUMERIC(10,2) NOT NULL, min_spend NUMERIC(10,2) DEFAULT 0, stackable BOOLEAN NOT NULL DEFAULT false, usage_limit INTEGER, redeemed_count INTEGER NOT NULL DEFAULT 0, expires_at TIMESTAMPTZ);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Apply a valid percentage coupon | Correct discount computed |
| 2 | Apply an expired coupon | Rejected with `EXPIRED` |
| 3 | Apply below min spend | Rejected with `MIN_SPEND_NOT_MET` |
| 4 | Apply two stackable coupons | Both applied, correct combined total |
| 5 | Apply a non-stackable coupon with another | Second rejected |
| 6 | Apply an exhausted (usage limit reached) coupon | Rejected with `USAGE_LIMIT_REACHED` |
| 7 | Concurrent redemptions at exactly the last remaining use | Exactly one succeeds, not both |

## 8. Difficulty Level

🟡 Intermediate — layered business rules plus atomic usage-limit enforcement under concurrency.

## 9. Concepts Practiced

`api-validation`, `error-handling`, `transactions`, `database-integration`

## Stretch Goals (optional)

- Add category-restricted coupons (only applies to items in a given category).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
