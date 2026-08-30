# FastAPI Implementation Scaffold

Pythonic, FastAPI-idiomatic layout using routers, Pydantic schemas, a thin
service layer, and dependency injection via `Depends`.

```
fastapi/
├── pyproject.toml (or requirements.txt)
├── Dockerfile
├── docker-compose.yml            # if the problem needs DB/cache/queue
├── README.md                     # how to run, port, env vars
└── app/
    ├── main.py                   # FastAPI() app, router includes, middleware, startup/shutdown
    ├── api/
    │   └── v1/
    │       ├── routers/          # APIRouter per resource - thin, delegates to services
    │       └── deps.py           # Depends() providers: db session, current_user, pagination params
    ├── schemas/                  # Pydantic models: *Create, *Update, *Read (never reuse DB models as response models)
    ├── services/                 # business logic, framework-agnostic where possible
    ├── models/                   # SQLAlchemy ORM models (or Beanie/ODM models if document DB)
    ├── core/                     # config (pydantic-settings), security, exceptions
    └── db/
        ├── session.py            # engine/session factory
        └── migrations/           # Alembic
└── tests/
    ├── conftest.py                # fixtures: test client, test DB session
    ├── test_routers/
    └── test_services/
```

## Conventions

- Routers only parse/validate input (via Pydantic) and call a service;
  no business logic or raw SQL in router functions.
- Response models declared explicitly on every route
  (`response_model=schemas.TodoRead`) so FastAPI's generated OpenAPI stays
  accurate and diffable against the canonical `openapi.yaml`.
- DB access via a `Depends(get_db)` session dependency, not module-level
  globals.
- Custom exceptions caught by an `@app.exception_handler` mapping to the
  shared error envelope.
- Settings via `pydantic-settings` `BaseSettings`, loaded from env/`.env`.
- Tests: `pytest` + `httpx.AsyncClient`/`TestClient`, with a separate test
  DB (SQLite in-memory for unit tests, Testcontainers-Postgres for
  integration).

## Defaults

- Python 3.11+, FastAPI latest stable, `uv` or `pip-tools` for dependency
  management (document choice in the implementation's own README).
