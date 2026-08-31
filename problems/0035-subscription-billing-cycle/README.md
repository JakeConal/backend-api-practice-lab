# 0035 - Subscription Billing Cycle

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a subscription billing system: customers subscribe to a plan,
recurring invoices are generated automatically each billing cycle,
prorated upgrades/downgrades are computed correctly, and failed payments
trigger a dunning (retry) sequence before cancellation. This is the
recurring-revenue backend pattern behind Stripe Billing-style products —
mostly about correct date/money math and lifecycle state, not new
infra.

## 2. Functional Requirements

- [ ] Create a plan (name, price, billing interval e.g. monthly)
- [ ] Subscribe a customer to a plan — creates the first invoice
      immediately, sets `current_period_end`
- [ ] A background job generates a new invoice automatically when
      `current_period_end` is reached (simulate/fast-forward time in
      tests rather than waiting real time)
- [ ] Change plan mid-cycle: prorate the difference (credit for unused
      time on the old plan, charge for remaining time on the new plan) on
      the next invoice
- [ ] Simulate a failed payment on an invoice → subscription enters
      `past_due`; a dunning schedule retries (e.g. day 1, 3, 7); after
      exhausting retries without success, subscription becomes `canceled`
- [ ] Cancel a subscription (immediately, or "at period end" — support both)
- [ ] List a customer's invoices

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/plans` | Create a plan |
| POST | `/subscriptions` | Subscribe a customer to a plan |
| GET | `/subscriptions/{id}` | Get subscription status |
| POST | `/subscriptions/{id}/change-plan` | Change plan (prorated) |
| POST | `/subscriptions/{id}/cancel` | Cancel (immediate or at period end) |
| POST | `/invoices/{id}/simulate-payment` | Simulate a payment attempt (success/fail) for testing |
| GET | `/customers/{id}/invoices` | List a customer's invoices |

## 4. Request / Response Examples

### Subscribe

`201 Created`:
```json
{ "id": "sub_1", "customer_id": "cust_1", "plan_id": "plan_1", "status": "active", "current_period_end": "2026-09-30T00:00:00Z" }
```

### Change plan (prorated)

`200 OK`:
```json
{ "id": "sub_1", "plan_id": "plan_2", "status": "active", "next_invoice_preview": { "proration_credit_cents": -800, "new_plan_charge_cents": 2000, "total_due_cents": 1200 } }
```

### Cancel at period end

```http
POST /subscriptions/sub_1/cancel
{ "at_period_end": true }
```
`200 OK`:
```json
{ "id": "sub_1", "status": "active", "cancel_at_period_end": true }
```

## 5. Constraints

- Proration: linear by day within the billing period — document your
  exact formula.
- Dunning schedule: fixed retry days (e.g. 1, 3, 7 after failure), after
  which the subscription cancels automatically.
- `cancel_at_period_end: true` keeps the subscription `active` until
  `current_period_end`, then transitions to `canceled` without generating
  a further invoice.
- All money in integer cents, never floating point.

## 6. Suggested Database Schema

```sql
CREATE TABLE plans (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(100) NOT NULL, price_cents INTEGER NOT NULL, interval VARCHAR(20) NOT NULL);
CREATE TABLE subscriptions (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(), customer_id VARCHAR(100) NOT NULL, plan_id UUID NOT NULL REFERENCES plans(id),
    status VARCHAR(20) NOT NULL DEFAULT 'active', -- active|past_due|canceled
    current_period_end TIMESTAMPTZ NOT NULL, cancel_at_period_end BOOLEAN NOT NULL DEFAULT false,
    dunning_attempt INTEGER NOT NULL DEFAULT 0
);
CREATE TABLE invoices (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(), subscription_id UUID NOT NULL REFERENCES subscriptions(id),
    amount_cents INTEGER NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'open', -- open|paid|failed
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Subscribe | 201, first invoice created |
| 2 | Fast-forward to period end (simulated) | New invoice auto-generated |
| 3 | Change plan mid-cycle | Proration math matches manual calculation for the test fixture's dates/prices |
| 4 | Simulate failed payment | Subscription becomes `past_due` |
| 5 | Successful retry within dunning window | Subscription returns to `active` |
| 6 | All dunning retries exhausted | Subscription becomes `canceled`, no further invoices |
| 7 | Cancel immediately | `status: "canceled"` right away |
| 8 | Cancel at period end | Stays `active` until period end, then transitions, no extra invoice generated |
| 9 | List invoices | All invoices for the customer, correctly ordered |

## 8. Difficulty Level

🟠 Advanced — correct proration/date math plus a multi-state billing
lifecycle (active/past_due/canceled) with time-based background
transitions.

## 9. Concepts Practiced

`background-jobs`, `database-integration`, `error-handling`,
`system-design` (billing state machine, proration)

## Stretch Goals (optional)

- Add idempotent invoice generation (reuse 0018's pattern) to guard
  against double-invoicing on retry.
- Add webhook notifications on status changes (reuse 0007).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
