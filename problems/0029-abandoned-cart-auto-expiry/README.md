# 0029 - Abandoned Cart Auto-Expiry

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a shopping cart API where carts automatically expire after a period
of inactivity, releasing any reserved stock (conceptually pairs well with
problem 0013's reservation system, but this problem's own scope is the
cart lifecycle and expiry mechanism itself, using a simple stock model).
Practices TTL-based background expiry — a very common e-commerce pattern.

## 2. Functional Requirements

- [ ] Create/get a cart for a user (one active cart per user)
- [ ] Add/update/remove line items in a cart
- [ ] Any write to a cart refreshes its `expires_at` (sliding expiration,
      e.g. 30 minutes of inactivity)
- [ ] A cart that has been inactive past `expires_at` is automatically
      marked `abandoned` — subsequent reads return 404 as if it didn't
      exist, and a background sweep (or lazy check) actually transitions it
- [ ] Checkout a cart (marks it `converted`, no longer modifiable)
- [ ] List a user's cart history (active + abandoned + converted)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/carts` | Create a cart for a user (or return existing active one) |
| GET | `/carts/{id}` | Get a cart (404 if expired/abandoned) |
| POST | `/carts/{id}/items` | Add/update a line item |
| DELETE | `/carts/{id}/items/{sku}` | Remove a line item |
| POST | `/carts/{id}/checkout` | Convert the cart (checkout) |
| GET | `/users/{userId}/carts` | List a user's cart history |

## 4. Request / Response Examples

### Add item

```http
POST /carts/c1/items
{ "sku": "widget-1", "quantity": 2 }
```
`200 OK`:
```json
{ "id": "c1", "status": "active", "items": [{ "sku": "widget-1", "quantity": 2 }], "expires_at": "2026-08-30T12:30:00Z" }
```

### Get an expired cart

`404 Not Found`:
```json
{ "error": { "code": "CART_NOT_FOUND", "message": "Cart c1 not found or has expired", "details": {} } }
```

## 5. Constraints

- Expiry window: 30 minutes of inactivity (configurable), sliding — any
  write resets the countdown, reads do not.
- A cart past its `expires_at` must behave as not-found on every read
  path even if the background sweep hasn't physically processed it yet
  (i.e. check `expires_at` lazily on read too, don't rely solely on the
  sweep's timing).
- `checkout` on an already-expired or already-converted cart is rejected
  (404/409 respectively).
- One active cart per user — creating a cart while one is already active
  returns the existing one rather than creating a second.

## 6. Suggested Database Schema

```sql
CREATE TABLE carts (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    user_id VARCHAR(100) NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'active', -- active|abandoned|converted
    expires_at TIMESTAMPTZ NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE TABLE cart_items (
    cart_id UUID NOT NULL REFERENCES carts(id),
    sku VARCHAR(100) NOT NULL,
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    PRIMARY KEY (cart_id, sku)
);
CREATE INDEX idx_carts_user_status ON carts(user_id, status);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a cart | 201, `status: "active"` |
| 2 | Create a second cart for the same user while one is active | Returns the existing active cart, not a new one |
| 3 | Add an item, then get before expiry | 200, item present |
| 4 | Add an item, wait past expiry (simulate via clock injection/short TTL in tests), then get | 404 |
| 5 | Write to a cart resets `expires_at` | Verified: a write shortly before the original expiry keeps it alive past that point |
| 6 | Checkout an active cart | 200/204, `status: "converted"` |
| 7 | Checkout an expired cart | 404 |
| 8 | Checkout an already-converted cart | 409 |
| 9 | List cart history | Includes active, abandoned, and converted carts for the user |

## 8. Difficulty Level

🟡 Intermediate — sliding TTL expiry with lazy + background enforcement is
a step beyond plain CRUD, but the domain itself (a cart) is simple.

## 9. Concepts Practiced

`crud`, `database-integration`, `background-jobs`, `error-handling`,
`api-validation`

## Stretch Goals (optional)

- Integrate with problem 0013's stock reservation: reserve stock on add,
  release on expiry.
- Send an "abandoned cart" notification event on transition (pairs with
  problem 0007's webhook delivery).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
