# FastAPI Scaffold

Working starter: routers/schemas/services split, in-memory example
resource, health check, `/docs` Swagger UI, shared error-envelope exception
handlers, and a test suite — copy this whole folder as the starting point
for a new `implementations/fastapi/`.

## Setup

```bash
cp -r templates/frameworks/fastapi/scaffold/. problems/NNNN-slug/implementations/fastapi
cd problems/NNNN-slug/implementations/fastapi

python -m venv .venv
source .venv/Scripts/activate   # git-bash; on Windows PowerShell use: .venv\Scripts\Activate.ps1; cmd.exe use: .venv\Scripts\activate.bat
pip install -r requirements.txt
cp .env.example .env
```

## Run

```bash
uvicorn app.main:app --reload
curl localhost:8000/health
# Swagger UI: http://localhost:8000/docs
```

## Test

```bash
python -m pytest -v
```

## What's included

- `app/main.py` — app instance, router registration, exception handlers
- `app/core/config.py` — `pydantic-settings` env-driven config
- `app/core/errors.py` — domain exceptions mapped to the shared error envelope
- `app/schemas/example.py` — Pydantic request/response models
- `app/services/example_service.py` — in-memory business logic
- `app/api/v1/routers/examples.py` — thin router, `Depends()`-injected service
- `tests/` — `pytest` + `TestClient`, 5 passing tests covering CRUD + 404 + validation
- `Dockerfile`

## Next steps for a real problem

1. Rename `Example*` to the problem's real domain.
2. Swap the in-memory dict in `ExampleService` for SQLAlchemy + a real DB
   (add `app/db/session.py` + `app/models/`, wire via `Depends(get_db)`).
3. Add a `docker-compose.yml` here if the problem needs a DB/cache.
4. Build out routers to match the problem's `openapi.yaml`, and diff
   FastAPI's generated `/openapi.json` against the canonical spec.

See `templates/frameworks/fastapi/README.md` for full conventions and the
pre-implementation checklist.
