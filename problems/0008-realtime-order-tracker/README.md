# 0008 - Real-Time Order Status Tracker

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build an order tracking system where clients open a WebSocket connection
to watch a specific order's status change in real time (e.g.
`placed → confirmed → preparing → out_for_delivery → delivered`), while a
separate REST API lets staff update order status. This problem is about
WebSocket connection lifecycle, targeted broadcast (only clients watching
a given order receive its updates), and keeping REST + WebSocket state
consistent.

## 2. Functional Requirements

- [ ] Create an order via REST (status starts at `placed`)
- [ ] Get an order's current status via REST
- [ ] Update an order's status via REST (staff-only action; validate legal
      transitions — no jumping backward or skipping illegally)
- [ ] Open a WebSocket connection scoped to one order id and receive the
      current status immediately on connect
- [ ] Receive a push message every time that order's status changes,
      for as long as the socket stays open
- [ ] Support multiple concurrent watchers on the same order (all get the
      same broadcast)
- [ ] Gracefully handle a watcher connecting to a non-existent order
      (reject the connection) and disconnecting/reconnecting

## 3. API Endpoints

### REST

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/orders` | Create an order | No |
| GET | `/orders/{id}` | Get current order status | No |
| PATCH | `/orders/{id}/status` | Update order status (staff) | No |

### WebSocket

| Path | Description |
|---|---|
| `WS /orders/{id}/watch` | Subscribe to real-time status updates for one order |

## 4. Request / Response Examples

### Create an order

```http
POST /orders
Content-Type: application/json

{ "customer_id": "cust_1", "items": [{ "sku": "sku_1", "qty": 2 }] }
```

`201 Created`:
```json
{ "id": "ord_1", "status": "placed", "customer_id": "cust_1", "created_at": "2026-08-30T12:00:00Z" }
```

### Update status (REST, staff action)

```http
PATCH /orders/ord_1/status
Content-Type: application/json

{ "status": "confirmed" }
```

`200 OK`:
```json
{ "id": "ord_1", "status": "confirmed", "updated_at": "2026-08-30T12:01:00Z" }
```

### Illegal transition

`409 Conflict`:
```json
{
  "error": {
    "code": "ILLEGAL_STATUS_TRANSITION",
    "message": "Cannot transition from delivered to placed",
    "details": { "from": "delivered", "to": "placed" }
  }
}
```

### WebSocket message on connect and on each update

```json
{ "type": "status_update", "order_id": "ord_1", "status": "confirmed", "at": "2026-08-30T12:01:00Z" }
```

### WebSocket close on invalid order

Connection is rejected/closed immediately with a close code and reason
(e.g. `4004 Order not found`) rather than accepted and then errored.

## 5. Constraints

- Legal status sequence (linear, no skipping):
  `placed → confirmed → preparing → out_for_delivery → delivered`.
  A `cancelled` state is reachable from any status except `delivered`.
  Any other transition is rejected with 409.
- WebSocket message format is fixed JSON as shown above — don't send raw
  strings.
- A REST status update must reach *every* currently-connected watcher for
  that order before the REST response confirms the change was
  saved+broadcast (or document if your implementation broadcasts
  asynchronously instead — state your choice and tradeoff).
- Watchers connecting to a non-existent or already-`delivered`/`cancelled`
  terminal order should still succeed and get the current (terminal)
  status once, then the server may close the connection since no further
  updates will occur (document your choice).

## 6. Suggested Database Schema

```sql
CREATE TABLE orders (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    customer_id VARCHAR(100) NOT NULL,
    status VARCHAR(30) NOT NULL DEFAULT 'placed',
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE order_items (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    order_id UUID NOT NULL REFERENCES orders(id) ON DELETE CASCADE,
    sku VARCHAR(100) NOT NULL,
    qty INTEGER NOT NULL CHECK (qty > 0)
);
```
WebSocket connections/subscriptions are runtime state (in-memory
map of `order_id -> set of connections`), not persisted.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create order | 201, `status: "placed"` |
| 2 | Watch an order, then no updates occur | On connect, immediately receive current status once |
| 3 | Watch an order, then PATCH its status via REST | Watcher receives a `status_update` push matching the new status |
| 4 | Two watchers on the same order | Both receive every update |
| 5 | Watch a non-existent order id | Connection rejected/closed with an appropriate close code |
| 6 | PATCH with a legal transition | 200, status updated |
| 7 | PATCH with an illegal transition (e.g. skip backward) | 409 |
| 8 | PATCH `cancelled` from any non-terminal status | 200 |
| 9 | PATCH any status once already `delivered` | 409 |
| 10 | Watcher disconnects and reconnects | Reconnect receives current status immediately, same as a fresh connect |

## 8. Difficulty Level

🟠 Advanced — real-time bidirectional connections, targeted broadcast
scoping, and a status state machine push this beyond typical CRUD/REST
problems, matching the Advanced rubric in `docs/difficulty-levels.md`.

## 9. Concepts Practiced

`websockets`, `rest-fundamentals`, `api-validation`, `error-handling`,
`system-design` (broadcast scoping, connection lifecycle)

## Stretch Goals (optional)

- Add `authentication`/`authorization`: only the customer who owns the
  order (or staff) may watch/update it.
- Add `message-queues`: publish status changes to a queue/pub-sub layer
  so the WebSocket server can scale horizontally across multiple
  instances (in-memory broadcast alone won't work multi-instance).
- Add `observability`: expose current watcher count per order.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
