from fastapi import FastAPI

from app.api.v1.routers import examples
from app.core.errors import register_exception_handlers

app = FastAPI(title="scaffold", version="0.1.0")

register_exception_handlers(app)
app.include_router(examples.router, prefix="/examples", tags=["examples"])


@app.get("/health")
def health() -> dict:
    return {"status": "ok"}
