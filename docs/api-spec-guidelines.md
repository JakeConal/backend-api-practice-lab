# API Spec Guidelines

Every problem that exposes HTTP endpoints should ship an `openapi.yaml`
(OpenAPI 3.0+) in its root, next to `README.md`. This is the cross-framework
contract: every `implementations/<framework>/` must conform to it.

## Why OpenAPI as the contract

- Lets you smoke-test any implementation with the same tool
  (Swagger UI, Postman collection generated from the spec, `curl` scripts).
- Forces you to pin down request/response shapes *before* writing framework
  code — good practice for real API design.
- Makes cross-framework diffing objective: if implementation X returns a
  field the spec doesn't declare, that's a bug in X, not a "style
  difference".

## Minimum contents

For each endpoint, the spec must define:

1. Path + HTTP method
2. Path/query parameters (with type + required/optional)
3. Request body schema (for POST/PUT/PATCH)
4. Response schema per status code actually used (200/201/204, 400, 401,
   403, 404, 409, 422, 429, 500 as applicable)
5. `components.schemas` for shared DTOs (avoid duplicating inline)

## Conventions

- **Base path**: none baked into `servers:` beyond `http://localhost:<port>`
  — each implementation picks its own port, documented in its own README.
- **Error envelope** (used by every problem unless the README says otherwise):
  ```json
  {
    "error": {
      "code": "RESOURCE_NOT_FOUND",
      "message": "Todo with id 42 not found",
      "details": {}
    }
  }
  ```
- **Timestamps**: ISO 8601 UTC, e.g. `2026-08-30T12:00:00Z`.
- **IDs**: UUIDv4 strings unless the problem explicitly practices
  auto-increment integer IDs (state this in the README's Constraints).
- **Pagination envelope** (cursor or offset — state which per problem):
  ```json
  {
    "items": [ ... ],
    "page": 1,
    "page_size": 20,
    "total": 137
  }
  ```

## Validating a spec

Use any OpenAPI 3 linter/validator before committing, e.g.:

```bash
npx @redocly/cli lint problems/0001-crud-todo-api/openapi.yaml
```

## Using the spec while implementing

- Spring Boot: springdoc-openapi can serve the same spec at `/swagger-ui`,
  or hand-write controllers to match it exactly.
- FastAPI: FastAPI auto-generates its own OpenAPI from Pydantic models —
  after implementing, diff its generated schema against the canonical
  `openapi.yaml` to confirm you match the contract.
- Go / NestJS / C++: no forced auto-generation — match the contract by hand
  and verify with example requests from the README.
