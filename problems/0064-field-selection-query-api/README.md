# 0064 - Field Selection & Sparse Fieldsets API

> Difficulty: 🟢 Beginner

## 1. Problem Description

Let clients request only the fields they need from a resource
(`?fields=id,name,price`) and expand related resources on demand
(`?include=reviews`), reducing over-fetching — practicing the query-param
contract patterns behind GraphQL-lite / JSON:API sparse fieldsets
without adopting a full GraphQL stack.

## 2. Functional Requirements

- [ ] Get a resource (product) with all fields by default
- [ ] `fields` query param: return only the requested top-level fields
- [ ] `include` query param: expand named relations (e.g. `reviews`,
      `category`) that are omitted by default to avoid over-fetching
- [ ] Reject unknown field/include names with a clear 400 error listing
      the invalid names
- [ ] Apply the same `fields`/`include` contract consistently on both
      single-resource GET and list GET endpoints

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/products/{id}?fields=&include=` | Single resource, sparse fields + includes |
| GET | `/products?fields=&include=` | List, same contract |

## 4. Request / Response Examples

### Sparse fields
```
GET /products/p1?fields=id,name
```
```json
{ "id": "p1", "name": "Widget" }
```

### Unknown field
```
GET /products/p1?fields=id,bogus_field
```
`400 Bad Request`:
```json
{ "error": { "code": "INVALID_FIELDS", "message": "Unknown fields: bogus_field", "details": { "invalid": ["bogus_field"] } } }
```

### Include
```
GET /products/p1?include=reviews
```
```json
{ "id": "p1", "name": "Widget", "price": 9.99, "reviews": [{ "id": "r1", "rating": 5 }] }
```

## 5. Constraints

- `fields` omitted: return the full default field set (excluding heavy relations, which require explicit `include`).
- `include` omitted: relations never appear in the response, even if requested via `fields` (fields only controls scalar/top-level fields, not relations).
- Unknown names in either param → 400 listing exactly which names were invalid.

## 6. Suggested Database Schema

```sql
CREATE TABLE products (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, price NUMERIC(10,2) NOT NULL, description TEXT);
CREATE TABLE reviews (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), product_id UUID NOT NULL REFERENCES products(id), rating INTEGER NOT NULL);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Get with no query params | Full default fields, no relations |
| 2 | Get with `fields=id,name` | Only those two fields present |
| 3 | Get with an unknown field name | 400 listing the invalid name |
| 4 | Get with `include=reviews` | Relation array included |
| 5 | Get with an unknown include name | 400 |
| 6 | List endpoint with the same params | Contract applies identically to every item in the list |

## 8. Difficulty Level

🟢 Beginner — pure request-shaping/response-shaping logic, no external state complexity.

## 9. Concepts Practiced

`rest-fundamentals`, `api-validation`, `filtering-sorting`

## Stretch Goals (optional)

- Support nested field selection within an included relation (e.g. `include=reviews&reviews.fields=rating`).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
