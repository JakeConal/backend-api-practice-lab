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

## Project Initialization

**Fastest path — copy the ready-made, verified scaffold:**
```bash
cp -r templates/frameworks/fastapi/scaffold/. problems/NNNN-slug/implementations/fastapi
cd problems/NNNN-slug/implementations/fastapi
python -m venv .venv && source .venv/Scripts/activate
pip install -r requirements.txt
cp .env.example .env
```
See `templates/frameworks/fastapi/scaffold/README.md` for what's included
and next steps. This scaffold is locally build/test/run verified.

**From scratch instead:**

Using `uv` (recommended — fast, lockfile-based):
```bash
mkdir -p problems/NNNN-slug/implementations/fastapi
cd problems/NNNN-slug/implementations/fastapi

uv init --python 3.11 --name NNNN-slug
uv add fastapi "uvicorn[standard]" pydantic-settings

# add per problem as needed:
uv add sqlalchemy alembic psycopg[binary]     # database-integration problems
uv add "python-jose[cryptography]" passlib[bcrypt]  # auth problems
uv add redis                                   # caching/rate-limiting problems
uv add --dev pytest pytest-asyncio httpx
```

Or with plain `venv` + `pip`:
```bash
python -m venv .venv
source .venv/Scripts/activate   # git-bash on Windows; use .venv\Scripts\activate.bat for cmd
pip install fastapi "uvicorn[standard]" pydantic-settings
pip freeze > requirements.txt
```

Scaffold the folders and a minimal health check before real logic:
```bash
mkdir -p app/api/v1/routers app/schemas app/services app/models app/core app/db tests
```
```python
# app/main.py
from fastapi import FastAPI

app = FastAPI(title="NNNN-slug")

@app.get("/health")
def health():
    return {"status": "ok"}
```

### Pre-implementation checklist

1. `uv run uvicorn app.main:app --reload` (or `uvicorn app.main:app --reload`
   in the activated venv) — confirm `GET /health` responds and
   `/docs` (Swagger UI) loads before writing real endpoints.
2. Add `app/core/config.py` with a `pydantic-settings` `BaseSettings` class
   reading from `.env`; commit a `.env.example`, never a real `.env`.
3. If the problem needs a DB, wire `app/db/session.py` (SQLAlchemy engine)
   + `alembic init app/db/migrations`, confirm `alembic upgrade head` runs
   against a local/dockerized Postgres before modeling real tables.
4. Add `tests/conftest.py` with a `TestClient` fixture and one placeholder
   test hitting `/health`, confirm `pytest` passes green.
5. Only then build routers/schemas/services against the problem's
   `openapi.yaml`, and periodically diff FastAPI's generated `/openapi.json`
   against the canonical spec.
