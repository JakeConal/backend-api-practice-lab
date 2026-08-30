# 0003 - Paginated Product Catalog

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a read-heavy product catalog API: a large collection of products
that clients browse via cursor/offset pagination, filter by category and
price range, and sort by price or name. This problem is about query
complexity and index-aware design, not CRUD depth — writes are minimal
(admin-only create/update).

## 2. Functional Requirements

- [ ] List products with offset-based pagination (`page`, `page_size`)
- [ ] Filter by `category` (exact match) and `min_price`/`max_price`
- [ ] Sort by `price` or `name`, ascending or descending
- [ ] Get a single product by id
- [ ] Create/update/delete a product (admin-only — reuse or stub the JWT
      auth from 0002; a simple static admin API key is acceptable if not
      combining with 0002)
- [ ] Combine filters + sort + pagination correctly (e.g. filtered set is
      paginated, not the full table)
- [ ] Seed script/fixture producing at least 200 products for realistic
      pagination testing

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| GET | `/products` | List products (paginated, filterable, sortable) | No |
| GET | `/products/{id}` | Get one product | No |
| POST | `/products` | Create a product | Yes (admin) |
| PUT | `/products/{id}` | Replace a product | Yes (admin) |
| DELETE | `/products/{id}` | Delete a product | Yes (admin) |

## 4. Request / Response Examples

### List with filters

```http
GET /products?category=electronics&min_price=50&max_price=500&sort=price&order=asc&page=2&page_size=20
```

`200 OK`:
```json
{
  "items": [
    {
      "id": "3fa85f64-5717-4562-b3fc-2c963f66afa6",
      "name": "Wireless Mouse",
      "category": "electronics",
      "price": 59.99,
      "stock": 120,
      "created_at": "2026-08-30T12:00:00Z"
    }
  ],
  "page": 2,
  "page_size": 20,
  "total": 143
}
```

### Invalid filter

`400 Bad Request`:
```json
{
  "error": {
    "code": "INVALID_QUERY_PARAM",
    "message": "min_price must be less than or equal to max_price",
    "details": { "min_price": 500, "max_price": 50 }
  }
}
```

## 5. Constraints

- `page_size` max 100 (reject or clamp — pick one and document it).
- `price` stored as a decimal/cents-safe type — never a floating point
  that can misround currency (use `DECIMAL`/`NUMERIC` in SQL, integer
  cents or a decimal library in code).
- `sort` restricted to an allow-list (`price`, `name`) — reject anything
  else with 400 to avoid arbitrary SQL injection via sort field.
- Dataset large enough (200+ rows) that pagination/index behavior is
  actually observable, not trivially fast regardless of implementation.

## 6. Suggested Database Schema

```sql
CREATE TABLE products (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    name VARCHAR(255) NOT NULL,
    category VARCHAR(100) NOT NULL,
    price NUMERIC(10,2) NOT NULL CHECK (price >= 0),
    stock INTEGER NOT NULL DEFAULT 0,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE INDEX idx_products_category ON products(category);
CREATE INDEX idx_products_price ON products(price);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | List with no params | 200, default page 1, page_size 20, `total` = full count |
| 2 | Filter by category with matches | 200, only that category returned |
| 3 | Filter by category with no matches | 200, `items: []`, `total: 0` |
| 4 | `min_price` > `max_price` | 400 |
| 5 | Sort by price ascending | 200, items non-decreasing by price |
| 6 | Sort by an disallowed field (e.g. `sort=stock`) | 400 |
| 7 | `page_size` above max | 400 or clamped to max (per documented choice) |
| 8 | Get product by id | 200 |
| 9 | Get unknown id | 404 |
| 10 | Create as non-admin | 401/403 |
| 11 | Create as admin with valid payload | 201 |
| 12 | Combined filter+sort+pagination consistency | page 2 of a filtered, sorted set contains the correct slice, verified against an unpaginated reference query |

## 8. Difficulty Level

🟡 Intermediate — real DB with indexes, non-trivial query composition
(filter + sort + paginate together), input validation against an allow-list
to prevent injection via sort field.

## 9. Concepts Practiced

`pagination`, `filtering-sorting`, `database-integration`, `api-validation`,
`error-handling`, `authorization`

## Stretch Goals (optional)

- Switch to cursor-based pagination and compare tradeoffs in the README.
- Add `caching` for the most common filter combinations (e.g. category
  listing pages) with explicit invalidation on writes.
- Add full-text search on product name.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
