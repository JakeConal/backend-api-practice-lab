from fastapi.testclient import TestClient


def test_health(client: TestClient) -> None:
    resp = client.get("/health")
    assert resp.status_code == 200
    assert resp.json() == {"status": "ok"}


def test_create_and_get_example(client: TestClient) -> None:
    create_resp = client.post("/examples/", json={"name": "test"})
    assert create_resp.status_code == 201
    created = create_resp.json()
    assert created["name"] == "test"
    assert "id" in created

    get_resp = client.get(f"/examples/{created['id']}")
    assert get_resp.status_code == 200
    assert get_resp.json()["id"] == created["id"]


def test_create_example_validation_error(client: TestClient) -> None:
    resp = client.post("/examples/", json={"name": ""})
    assert resp.status_code == 422  # FastAPI/Pydantic validation error


def test_get_example_not_found(client: TestClient) -> None:
    resp = client.get("/examples/does-not-exist")
    assert resp.status_code == 404
    body = resp.json()
    assert body["error"]["code"] == "NOT_FOUND"


def test_delete_example(client: TestClient) -> None:
    created = client.post("/examples/", json={"name": "to-delete"}).json()
    delete_resp = client.delete(f"/examples/{created['id']}")
    assert delete_resp.status_code == 204

    get_resp = client.get(f"/examples/{created['id']}")
    assert get_resp.status_code == 404
