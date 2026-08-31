from fastapi import APIRouter, Depends, status

from app.schemas.example import ExampleCreate, ExampleRead
from app.services.example_service import ExampleService, example_service

router = APIRouter()


def get_service() -> ExampleService:
    return example_service


@router.get("/", response_model=list[ExampleRead])
def list_examples(service: ExampleService = Depends(get_service)) -> list[ExampleRead]:
    return service.list()


@router.post("/", response_model=ExampleRead, status_code=status.HTTP_201_CREATED)
def create_example(
    payload: ExampleCreate, service: ExampleService = Depends(get_service)
) -> ExampleRead:
    return service.create(payload.name)


@router.get("/{item_id}", response_model=ExampleRead)
def get_example(item_id: str, service: ExampleService = Depends(get_service)) -> ExampleRead:
    return service.get(item_id)


@router.delete("/{item_id}", status_code=status.HTTP_204_NO_CONTENT)
def delete_example(item_id: str, service: ExampleService = Depends(get_service)) -> None:
    service.delete(item_id)
