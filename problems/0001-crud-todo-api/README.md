# 0001 - CRUD Todo API

> Difficulty: 🟢 Beginner

## 1. Problem Description

Build a single-resource Todo API: create, read, update, delete, and list
todo items. No auth, no relations — this problem exists purely to learn a
framework's routing, request binding, validation, and JSON serialization
basics before layering on harder concepts in later problems.

## 2. Functional Requirements

- [ ] Create a todo with a title (required) and optional description
- [ ] List all todos, paginated
- [ ] Get a single todo by id
- [ ] Update a todo's title/description/completed flag (full replace via PUT
      and partial via PATCH)
- [ ] Delete a todo
- [ ] Mark a todo complete/incomplete (can reuse PATCH)
- [ ] Return proper 404s for unknown ids and 400s for invalid payloads

Non-functional: none beyond baseline correctness — this is a warm-up
problem.

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| GET | `/todos` | List todos (paginated) | No |
| GET | `/todos/{id}` | Get one todo | No |
| POST | `/todos` | Create a todo | No |
| PUT | `/todos/{id}` | Replace a todo | No |
| PATCH | `/todos/{id}` | Partially update (e.g. toggle completed) | No |
| DELETE | `/todos/{id}` | Delete a todo | No |

Full contract: [`openapi.yaml`](./openapi.yaml)

## 4. Request / Response Examples

### Create

```http
POST /todos
Content-Type: application/json

{
  "title": "Write project README",
  "description": "Cover setup and usage"
}
```

`201 Created`:
```json
{
  "id": "3fa85f64-5717-4562-b3fc-2c963f66afa6",
  "title": "Write project README",
  "description": "Cover setup and usage",
  "completed": false,
  "created_at": "2026-08-30T12:00:00Z",
  "updated_at": "2026-08-30T12:00:00Z"
}
```

### Toggle complete

```http
PATCH /todos/3fa85f64-5717-4562-b3fc-2c963f66afa6
Content-Type: application/json

{ "completed": true }
```

`200 OK`: same shape as above with `"completed": true` and updated
`updated_at`.

### Not found

`404 Not Found`:
```json
{
  "error": {
    "code": "TODO_NOT_FOUND",
    "message": "Todo with id 3fa85f64-... not found",
    "details": {}
  }
}
```

## 5. Constraints

- `title`: required, 1-200 characters.
- `description`: optional, up to 2000 characters.
- IDs: UUIDv4.
- No auth — anyone can CRUD any todo (deliberately simple for this
  problem; auth is practiced in 0002).
- Persistence: in-memory is acceptable for this problem; a real DB is
  optional stretch.

## 6. Suggested Database Schema

```sql
CREATE TABLE todos (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    title VARCHAR(200) NOT NULL,
    description VARCHAR(2000),
    completed BOOLEAN NOT NULL DEFAULT false,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create with valid title only | 201, `description` null, `completed` false |
| 2 | Create with empty title | 400, error envelope |
| 3 | Create with title > 200 chars | 400 |
| 4 | Get existing todo | 200, correct body |
| 5 | Get unknown id | 404 |
| 6 | List with no todos | 200, `items: []`, `total: 0` |
| 7 | List with pagination (page 2) | 200, correct slice |
| 8 | PUT replacing all fields | 200, fields fully replaced |
| 9 | PATCH only `completed` | 200, only that field changes, others untouched |
| 10 | Delete then get | 204 on delete, 404 on subsequent get |
| 11 | Delete unknown id | 404 |

## 8. Difficulty Level

🟢 Beginner — single resource, no auth, no external dependencies required.
Matches the Beginner rubric in `docs/difficulty-levels.md` exactly.

## 9. Concepts Practiced

`rest-fundamentals`, `crud`, `api-validation`, `error-handling`, `pagination`

## Stretch Goals (optional)

- Add `filtering-sorting` by `completed` status and `created_at`.
- Swap in-memory storage for a real DB (`database-integration`).
- Add `testing` depth: contract tests run against the OpenAPI spec.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
