# 0041 - Wishlist API

> Difficulty: 🟢 Beginner

## 1. Problem Description

A user's saved-items wishlist: add/remove products, list with pagination,
check membership. Simple many-to-many relationship modeling as a
beginner-friendly follow-up to plain CRUD.

## 2. Functional Requirements

- [ ] Add a product to a user's wishlist (idempotent — adding twice is a no-op)
- [ ] Remove a product from the wishlist
- [ ] List a user's wishlist (paginated), each item enriched with basic product info
- [ ] Check if a specific product is in a user's wishlist (cheap boolean check)
- [ ] Clear an entire wishlist

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/users/{userId}/wishlist/{productId}` | Add a product |
| DELETE | `/users/{userId}/wishlist/{productId}` | Remove a product |
| GET | `/users/{userId}/wishlist` | List wishlist (paginated) |
| GET | `/users/{userId}/wishlist/{productId}` | Check membership |
| DELETE | `/users/{userId}/wishlist` | Clear wishlist |

## 4. Request / Response Examples

### Add
`204 No Content` (idempotent, same response whether newly added or already present)

### List
```json
{ "items": [{ "product_id": "p1", "name": "Widget", "price": 9.99, "added_at": "2026-08-30T12:00:00Z" }], "page": 1, "page_size": 20, "total": 1 }
```

### Membership check
`200 OK`: `{ "in_wishlist": true }` — never 404 for a not-present item, always 200 with the boolean.

## 5. Constraints

- Adding an already-present product: 204, no duplicate row, `added_at` unchanged.
- Removing a not-present product: 204 (idempotent, not 404).

## 6. Suggested Database Schema

```sql
CREATE TABLE wishlist_items (
    user_id VARCHAR(100) NOT NULL,
    product_id UUID NOT NULL,
    added_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    PRIMARY KEY (user_id, product_id)
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Add a product | 204, appears in list |
| 2 | Add the same product twice | 204 both times, only one row |
| 3 | Remove a product | 204, no longer in list |
| 4 | Remove a non-present product | 204, no error |
| 5 | Membership check for present/absent products | Correct boolean both ways |
| 6 | List pagination | Correct paginated slices |
| 7 | Clear wishlist | List becomes empty |

## 8. Difficulty Level

🟢 Beginner — many-to-many join table with idempotent semantics.

## 9. Concepts Practiced

`crud`, `database-integration`, `pagination`, `idempotency`

## Stretch Goals (optional)

- Add wishlist sharing (a public read-only URL for someone else's wishlist).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
