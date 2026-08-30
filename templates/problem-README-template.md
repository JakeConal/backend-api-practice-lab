# NNNN - Problem Title

> Difficulty: 🟢 Beginner | 🟡 Intermediate | 🟠 Advanced | 🔴 Expert (pick one)

## 1. Problem Description

One or two paragraphs describing the problem in plain language, as if
briefing a candidate. What system are they building and why?

## 2. Functional Requirements

- [ ] Requirement 1
- [ ] Requirement 2
- [ ] Requirement 3

Non-functional requirements (if relevant to this problem's difficulty):
- Performance/latency expectations
- Consistency expectations
- Security expectations

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| GET | `/resources` | List resources (paginated) | No |
| GET | `/resources/{id}` | Get one resource | No |
| POST | `/resources` | Create a resource | Yes |
| PUT | `/resources/{id}` | Replace a resource | Yes |
| PATCH | `/resources/{id}` | Partially update | Yes |
| DELETE | `/resources/{id}` | Delete a resource | Yes |

Full machine-readable contract: [`openapi.yaml`](./openapi.yaml)

## 4. Request / Response Examples

### Create a resource

Request:
```http
POST /resources
Content-Type: application/json

{
  "field": "value"
}
```

Response `201 Created`:
```json
{
  "id": "b3f1c2e0-...",
  "field": "value",
  "created_at": "2026-08-30T12:00:00Z"
}
```

### Error example

Response `404 Not Found`:
```json
{
  "error": {
    "code": "RESOURCE_NOT_FOUND",
    "message": "Resource with id 42 not found",
    "details": {}
  }
}
```

## 5. Constraints

- Input size / string length limits
- Rate limits (if any)
- ID format (UUID vs auto-increment — state which)
- Allowed values / enums
- Concurrency assumptions

## 6. Suggested Database Schema

```sql
CREATE TABLE resources (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    field VARCHAR(255) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

(Omit or replace this section entirely if the problem doesn't need a
persistent store.)

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create with valid payload | 201, body echoes fields + generated id |
| 2 | Create with missing required field | 400, error envelope, field named in `details` |
| 3 | Get existing resource by id | 200, correct body |
| 4 | Get non-existent id | 404, error envelope |
| 5 | Update someone else's resource (if auth applies) | 403 |
| 6 | Delete then get | 404 on the subsequent get |
| 7 | Pagination beyond last page | 200, empty `items`, correct `total` |

Add problem-specific edge cases beyond this baseline.

## 8. Difficulty Level

State the level and briefly justify it against `docs/difficulty-levels.md`.

## 9. Concepts Practiced

Pull tags from `docs/concepts-glossary.md`:

- `rest-fundamentals`
- `crud`
- ...

## Stretch Goals (optional)

Ideas to extend this problem beyond its base scope, for a harder pass:
- ...

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
