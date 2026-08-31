from app.core.errors import NotFoundError
from app.schemas.example import ExampleRead, new_example


class ExampleService:
    """In-memory example service. Swap the dict for a real repository
    (SQLAlchemy session, etc.) once a problem needs real persistence."""

    def __init__(self) -> None:
        self._items: dict[str, ExampleRead] = {}

    def list(self) -> list[ExampleRead]:
        return list(self._items.values())

    def get(self, item_id: str) -> ExampleRead:
        item = self._items.get(item_id)
        if item is None:
            raise NotFoundError(f"Resource with id {item_id} not found")
        return item

    def create(self, name: str) -> ExampleRead:
        item = new_example(name)
        self._items[item.id] = item
        return item

    def delete(self, item_id: str) -> None:
        if item_id not in self._items:
            raise NotFoundError(f"Resource with id {item_id} not found")
        del self._items[item_id]


# Module-level singleton is fine for this in-memory scaffold; replace with
# a Depends()-provided instance once real persistence needs a DB session.
example_service = ExampleService()
