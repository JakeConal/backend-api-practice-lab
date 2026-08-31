# 0013 - Inventory Reservation with Distributed Lock

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build an inventory reservation system for an e-commerce checkout flow:
when a customer adds an item to checkout, stock is "held" for a short
window (not yet deducted, but unavailable to others); the hold either
confirms (stock actually deducted) or expires/releases back to available
stock. Under concurrent requests for the last few units of a popular
item, the system must never oversell. This is the concurrency-correctness
problem behind every checkout flow.

## 2. Functional Requirements

- [ ] Seed/create a product with a stock quantity
- [ ] Reserve N units of a product for a hold window (e.g. 10 minutes) —
      reduces "available" stock immediately, without touching "total"
      stock, until confirmed or released
- [ ] Confirm a reservation: converts the hold into an actual stock
      deduction (permanent)
- [ ] Release a reservation (explicit cancel, or automatic on hold
      expiry): returns the held units back to available stock
- [ ] Get current stock: `total`, `reserved`, `available` (=`total - reserved`)
- [ ] Reject a reservation attempt that would exceed available stock
- [ ] Guarantee correctness under concurrent reservation attempts for the
      same product — the core exercise of this problem

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/products` | Create a product with stock | No |
| GET | `/products/{id}` | Get current stock breakdown | No |
| POST | `/products/{id}/reservations` | Reserve N units | No |
| POST | `/reservations/{id}/confirm` | Confirm a reservation (deduct stock) | No |
| POST | `/reservations/{id}/release` | Release a reservation (return stock) | No |
| GET | `/reservations/{id}` | Get reservation status | No |

## 4. Request / Response Examples

### Create a product

```http
POST /products
Content-Type: application/json

{ "name": "Limited Edition Sneaker", "stock": 5 }
```

`201 Created`:
```json
{ "id": "prod_1", "name": "Limited Edition Sneaker", "total": 5, "reserved": 0, "available": 5 }
```

### Reserve

```http
POST /products/prod_1/reservations
Content-Type: application/json

{ "quantity": 2, "hold_seconds": 600 }
```

`201 Created`:
```json
{
  "id": "res_1",
  "product_id": "prod_1",
  "quantity": 2,
  "status": "held",
  "expires_at": "2026-08-30T12:10:00Z",
  "created_at": "2026-08-30T12:00:00Z"
}
```

### Over-reservation attempt

`409 Conflict`:
```json
{
  "error": {
    "code": "INSUFFICIENT_STOCK",
    "message": "Requested 4 but only 3 available",
    "details": { "requested": 4, "available": 3 }
  }
}
```

### Confirm

```http
POST /reservations/res_1/confirm
```

`200 OK`:
```json
{ "id": "res_1", "status": "confirmed" }
```
(Product's `total` decrements by the reserved quantity; `reserved` also
decrements by that amount, so `available` stays the same as it already
reflected the hold.)

## 5. Constraints

- `quantity`: positive integer, must not exceed currently available stock
  at reservation time.
- `hold_seconds`: reservation auto-expires (returns to available stock) if
  not confirmed/released before then — checked lazily on access or via a
  background sweep (document your choice, same pattern as problem 0009's
  visibility timeout).
- A reservation can only be confirmed or released once — repeating either
  action on an already-`confirmed`/`released` reservation returns 409, not
  a silent no-op.
- **Concurrency correctness**: two simultaneous reservation requests that
  together exceed available stock must result in exactly one succeeding
  (or both succeeding only if stock genuinely covers both) — never an
  oversell. Use a DB-level atomic update (`UPDATE ... WHERE available >=
  quantity`) or an explicit lock; a naive read-check-write is the bug this
  problem exists to catch.

## 6. Suggested Database Schema

```sql
CREATE TABLE products (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    name VARCHAR(255) NOT NULL,
    total INTEGER NOT NULL CHECK (total >= 0),
    reserved INTEGER NOT NULL DEFAULT 0 CHECK (reserved >= 0),
    CHECK (reserved <= total)
);

CREATE TABLE reservations (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    product_id UUID NOT NULL REFERENCES products(id),
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    status VARCHAR(20) NOT NULL DEFAULT 'held', -- held|confirmed|released|expired
    expires_at TIMESTAMPTZ NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```
The atomic reserve step:
```sql
UPDATE products SET reserved = reserved + $qty
WHERE id = $product_id AND (total - reserved) >= $qty
RETURNING *;
-- 0 rows updated => insufficient stock, return 409
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create product with stock 5 | `available: 5` |
| 2 | Reserve 2 units | 201, `available` on the product drops to 3 |
| 3 | Reserve more than available | 409, `INSUFFICIENT_STOCK` |
| 4 | Confirm a held reservation | 200, product `total` decreases by quantity, `available` unchanged |
| 5 | Release a held reservation | 200, product `available` increases back |
| 6 | Confirm an already-confirmed reservation | 409 |
| 7 | Release an already-released reservation | 409 |
| 8 | Reservation expires without action | Status becomes `expired`, stock returns to available |
| 9 | Concurrent reservation race for the last 2 units (5 simultaneous requests for 1 unit each) | Exactly 2 succeed, 3 receive 409 — verified under actual concurrent load, not sequential simulation |

## 8. Difficulty Level

🟠 Advanced — the entire problem hinges on a single concurrency-correctness
property (no oversell under concurrent load) that must be demonstrated,
not just claimed, matching the Advanced rubric in
`docs/difficulty-levels.md`.

## 9. Concepts Practiced

`transactions`, `database-integration`, `error-handling`,
`system-design` (locking strategy, hold/expire lifecycle)

## Stretch Goals (optional)

- Implement using an explicit Redis distributed lock (`SETNX`+TTL, or
  Redlock) instead of DB-level atomic updates, and compare tradeoffs.
- Add `background-jobs`: a sweeper that expires overdue holds instead of
  checking lazily on read.
- Extend to multi-item reservations (a "cart") that must atomically
  reserve stock across several products together, or none at all.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
