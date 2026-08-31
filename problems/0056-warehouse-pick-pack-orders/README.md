# 0056 - Warehouse Pick-Pack Order Fulfillment

> Difficulty: 🟠 Advanced

## 1. Problem Description

Track an order through warehouse fulfillment stages (pending → picking →
picked → packing → packed → shipped), assigning pick tasks to warehouse
workers and preventing two workers from picking the same order
simultaneously.

## 2. Functional Requirements

- [ ] Create a fulfillment order (line items, quantities, warehouse location hints)
- [ ] Claim a pick task (worker "checks out" the order for picking — exclusive claim)
- [ ] Mark items picked (partial picks allowed, tracked per line item)
- [ ] Complete picking → transitions to `picked`, releases claim
- [ ] Claim + complete packing similarly
- [ ] Mark shipped (terminal state)
- [ ] Prevent claiming an order already claimed by another worker (409)
- [ ] Auto-release a claim if the worker doesn't act within a timeout (stale claim recovery)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/orders` | Create fulfillment order |
| POST | `/orders/{id}/claim-pick` | Claim for picking |
| PATCH | `/orders/{id}/pick-items` | Record picked quantities |
| POST | `/orders/{id}/complete-pick` | Finish picking |
| POST | `/orders/{id}/claim-pack` | Claim for packing |
| POST | `/orders/{id}/complete-pack` | Finish packing |
| POST | `/orders/{id}/ship` | Mark shipped |

## 4. Request / Response Examples

### Claim already held
`409 Conflict`:
```json
{ "error": { "code": "ALREADY_CLAIMED", "message": "Order is already claimed by another worker", "details": { "claimed_by": "worker_2" } } }
```

## 5. Constraints

- A claim is exclusive: only the claiming worker can pick-items/complete-pick on that order while claimed.
- Claim timeout: e.g. 20 minutes of inactivity auto-releases the claim.
- State transitions are strictly ordered: cannot `ship` before `packed`, cannot `claim-pack` before `picked`.

## 6. Suggested Database Schema

```sql
CREATE TABLE fulfillment_orders (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), status VARCHAR(20) NOT NULL DEFAULT 'pending', claimed_by VARCHAR(100), claimed_at TIMESTAMPTZ, claim_stage VARCHAR(20));
CREATE TABLE order_line_items (order_id UUID NOT NULL REFERENCES fulfillment_orders(id), sku VARCHAR(50) NOT NULL, quantity INTEGER NOT NULL, picked_quantity INTEGER NOT NULL DEFAULT 0);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create an order | Status `pending` |
| 2 | Claim for picking | Status `picking`, claim recorded |
| 3 | Second worker attempts to claim same order | 409 |
| 4 | Record partial picks then complete | Status `picked`, claim released |
| 5 | Claim for packing before picking done | 409/400 (invalid transition) |
| 6 | Full pack→ship flow | Reaches `shipped` |
| 7 | Claim exceeds timeout without action | Claim auto-released, another worker can claim |

## 8. Difficulty Level

🟠 Advanced — exclusive claim/lease semantics plus a strict multi-stage state machine.

## 9. Concepts Practiced

`transactions`, `error-handling`, `api-validation`, `system-design`

## Stretch Goals (optional)

- Add multi-worker collaborative picking (split line items across workers instead of one exclusive claim per order).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
