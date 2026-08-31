from datetime import datetime, timezone
from uuid import uuid4

from pydantic import BaseModel, Field


class ExampleCreate(BaseModel):
    name: str = Field(min_length=1, max_length=200)


class ExampleRead(BaseModel):
    id: str
    name: str
    created_at: datetime


def new_example(name: str) -> ExampleRead:
    return ExampleRead(id=str(uuid4()), name=name, created_at=datetime.now(timezone.utc))
