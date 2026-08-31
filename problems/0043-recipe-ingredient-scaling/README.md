# 0043 - Recipe Ingredient Scaling

> Difficulty: 🟢 Beginner

## 1. Problem Description

Store recipes with ingredients+quantities for a base serving count;
compute scaled ingredient lists for an arbitrary target serving count.
Practices unit-aware numeric computation and clean response shaping.

## 2. Functional Requirements

- [ ] Create a recipe: name, base servings, list of `{ingredient, quantity, unit}`
- [ ] Get a recipe scaled to N servings — quantities linearly scaled,
      rounded sensibly (document rounding rule, e.g. 2 decimal places)
- [ ] List recipes (paginated)
- [ ] Update/delete a recipe

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/recipes` | Create |
| GET | `/recipes` | List (paginated) |
| GET | `/recipes/{id}?servings=N` | Get, optionally scaled |
| PATCH | `/recipes/{id}` | Update |
| DELETE | `/recipes/{id}` | Delete |

## 4. Request / Response Examples

### Get scaled
```http
GET /recipes/r1?servings=8
```
Base recipe serves 4 with 200g flour → scaled response: 400g flour.
```json
{ "id": "r1", "name": "Pancakes", "servings": 8, "ingredients": [{ "ingredient": "flour", "quantity": 400, "unit": "g" }] }
```

## 5. Constraints

- `servings`: positive integer, default = recipe's base servings if omitted.
- Scaling: `quantity * (target_servings / base_servings)`, rounded to 2 decimals.
- `base_servings`: positive integer, required at creation.

## 6. Suggested Database Schema

```sql
CREATE TABLE recipes (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, base_servings INTEGER NOT NULL CHECK (base_servings > 0));
CREATE TABLE recipe_ingredients (recipe_id UUID NOT NULL REFERENCES recipes(id), ingredient VARCHAR(100) NOT NULL, quantity NUMERIC(10,2) NOT NULL, unit VARCHAR(20) NOT NULL);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a recipe | 201 |
| 2 | Get without `servings` | Returns base quantities unchanged |
| 3 | Get with `servings=2x base` | All quantities exactly doubled |
| 4 | Get with `servings` producing a fractional result | Rounded to 2 decimals per documented rule |
| 5 | List paginated | Correct slices |
| 6 | Get unknown id | 404 |

## 8. Difficulty Level

🟢 Beginner — pure CRUD plus a small deterministic computation.

## 9. Concepts Practiced

`crud`, `api-validation`, `pagination`

## Stretch Goals (optional)

- Unit conversion (g↔oz, ml↔cups) instead of scaling within the same unit only.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
