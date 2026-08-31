# 0018 - Idempotent Payment API

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a simplified payment-charging API where every mutating request
carries a client-generated `Idempotency-Key`: retrying the exact same
request (e.g. after a network timeout where the client isn't sure if the
first attempt landed) must never double-charge, and must return the
original response instead of reprocessing. This is the pattern every real
payments API (Stripe, etc.) is built around, and the single most common
correctness bug in naive payment integrations.

## 2. Functional Requirements

- [ ] `POST /charges` requires an `Idempotency-Key` header
- [ ] First request with a given key: processes normally, stores the
      result keyed by that idempotency key
- [ ] Repeated request with the **same** key and **same** request body:
      returns the original stored response, without reprocessing (no
      double charge, no duplicate charge record)
- [ ] Repeated request with the **same** key but a **different** request
      body: rejected — this indicates client misuse (reusing a key for a
      different operation)
- [ ] Idempotency keys expire after a window (e.g. 24h) — a reused key
      after expiry is treated as a fresh request
- [ ] Get a charge's status by id
- [ ] Refund a charge (also idempotent via its own `Idempotency-Key`)
- [ ] Handle the "in-flight" case: a second request with the same key
      while the first is still processing (simulated concurrency) must
      not both proceed to charge

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/charges` | Create a charge (idempotent) | No |
| GET | `/charges/{id}` | Get charge status | No |
| POST | `/charges/{id}/refund` | Refund a charge (idempotent) | No |

## 4. Request / Response Examples

### First charge attempt

```http
POST /charges
Idempotency-Key: idem_abc123
Content-Type: application/json

{ "amount_cents": 1999, "currency": "USD", "customer_id": "cust_1" }
```

`201 Created`:
```json
{
  "id": "ch_1",
  "amount_cents": 1999,
  "currency": "USD",
  "customer_id": "cust_1",
  "status": "succeeded",
  "created_at": "2026-08-30T12:00:00Z"
}
```

### Retry with same key + same body

```http
POST /charges
Idempotency-Key: idem_abc123
Content-Type: application/json

{ "amount_cents": 1999, "currency": "USD", "customer_id": "cust_1" }
```

`201 Created`: **identical body to the first response**, including the
same `id` — no new charge created. Response should include a header
signaling this was a replay, e.g. `Idempotent-Replayed: true`.

### Retry with same key, different body

`409 Conflict`:
```json
{
  "error": {
    "code": "IDEMPOTENCY_KEY_REUSED",
    "message": "Idempotency-Key idem_abc123 was already used with a different request body",
    "details": {}
  }
}
```

### Missing idempotency key

`400 Bad Request`:
```json
{
  "error": {
    "code": "MISSING_IDEMPOTENCY_KEY",
    "message": "Idempotency-Key header is required for this endpoint",
    "details": {}
  }
}
```

## 5. Constraints

- `Idempotency-Key`: required on `POST /charges` and `POST
  /charges/{id}/refund`; opaque client-generated string, 1-255 chars.
- Key matching must consider the **request body fingerprint**, not just
  the key string — a hash of the normalized request body stored alongside
  the key.
- Key TTL: 24h (configurable). Document how you expire/prune stored keys.
- **Concurrency correctness**: if the same key arrives twice
  near-simultaneously, exactly one must actually process the charge; the
  other must either wait and return the same result, or receive a
  clear "still processing" signal (409/425) rather than also charging —
  document your chosen strategy.
- `amount_cents`: positive integer. `currency`: 3-letter code.

## 6. Suggested Database Schema

```sql
CREATE TABLE charges (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    amount_cents INTEGER NOT NULL CHECK (amount_cents > 0),
    currency CHAR(3) NOT NULL,
    customer_id VARCHAR(100) NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'succeeded', -- succeeded|refunded
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE idempotency_keys (
    key VARCHAR(255) PRIMARY KEY,
    request_hash VARCHAR(64) NOT NULL,   -- sha256 of the normalized request body
    response_status INTEGER,
    response_body JSONB,
    status VARCHAR(20) NOT NULL DEFAULT 'in_progress', -- in_progress|completed
    expires_at TIMESTAMPTZ NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```
The core flow: `INSERT ... ON CONFLICT DO NOTHING` (or equivalent atomic
"claim this key" operation) to detect whether this request is the first
to hold the key before doing any charge work.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Charge with a fresh key | 201, charge created |
| 2 | Retry same key + same body | 201, identical response body/id, no second charge row created |
| 3 | Retry same key + different body | 409, `IDEMPOTENCY_KEY_REUSED` |
| 4 | Charge without `Idempotency-Key` header | 400 |
| 5 | Reuse a key after it has expired | Treated as a fresh charge (new id) |
| 6 | Two near-simultaneous requests with the same key (concurrency test) | Exactly one charge row created total |
| 7 | Get charge by id | 200 |
| 8 | Refund with a fresh key | 200/201, charge status becomes `refunded` |
| 9 | Retry the refund with the same key | Idempotent — returns the same refund result, doesn't refund twice |

## 8. Difficulty Level

🟠 Advanced — correct idempotency requires atomic claim semantics under
concurrency (test case 6 specifically), body-fingerprint comparison, and
careful state modeling — matches the Advanced rubric in
`docs/difficulty-levels.md`.

## 9. Concepts Practiced

`idempotency`, `transactions`, `database-integration`, `api-validation`,
`error-handling`, `system-design` (concurrency-safe key claiming)

## Stretch Goals (optional)

- Add `rate-limiting` per customer on top of idempotency.
- Add a background sweeper to prune expired idempotency keys
  (`background-jobs`).
- Extend idempotency handling into a small reusable middleware/decorator
  usable by other endpoints beyond `/charges`.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
