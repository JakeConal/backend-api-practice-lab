# 0007 - Webhook Delivery Service

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build a webhook delivery system: clients register a target URL + list of
event types they want, the service accepts events and delivers them via
HTTP POST to every matching subscription, retries failed deliveries with
backoff, signs payloads so receivers can verify authenticity, and exposes
delivery history/status. This is the "outbound webhooks" half of systems
like Stripe/GitHub webhooks — practicing async delivery, retries, and
signature verification rather than typical inbound CRUD.

## 2. Functional Requirements

- [ ] Register a webhook subscription: target URL + list of subscribed
      event types + a generated signing secret
- [ ] List/get/delete a subscription
- [ ] Accept an event (`POST /events`) and asynchronously deliver it to
      every subscription matching that event type
- [ ] Sign each delivery payload with HMAC-SHA256 using the subscription's
      secret, sent as a `X-Webhook-Signature` header
- [ ] Retry failed deliveries (non-2xx response or timeout) with
      exponential backoff, up to a max attempt count
- [ ] Mark a delivery as `dead` after exhausting retries (dead-letter)
- [ ] List delivery attempts for a subscription (status, attempt count,
      last response code, timestamps)
- [ ] Allow manually retriggering a `dead` delivery

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/subscriptions` | Register a webhook subscription | No |
| GET | `/subscriptions` | List subscriptions | No |
| GET | `/subscriptions/{id}` | Get one subscription | No |
| DELETE | `/subscriptions/{id}` | Delete a subscription | No |
| POST | `/events` | Publish an event for delivery | No |
| GET | `/subscriptions/{id}/deliveries` | List delivery attempts (paginated) | No |
| POST | `/deliveries/{id}/retry` | Manually retrigger a dead delivery | No |

## 4. Request / Response Examples

### Register a subscription

```http
POST /subscriptions
Content-Type: application/json

{ "target_url": "https://example.com/hooks/orders", "event_types": ["order.created", "order.shipped"] }
```

`201 Created`:
```json
{
  "id": "sub_1",
  "target_url": "https://example.com/hooks/orders",
  "event_types": ["order.created", "order.shipped"],
  "secret": "whsec_3f9a...",
  "created_at": "2026-08-30T12:00:00Z"
}
```
(`secret` is only ever returned in full on creation — subsequent GETs mask
it, e.g. `whsec_3f9a****`.)

### Publish an event

```http
POST /events
Content-Type: application/json

{ "type": "order.created", "payload": { "order_id": "o_42", "total": 19.99 } }
```

`202 Accepted`:
```json
{ "event_id": "evt_1", "matched_subscriptions": 1 }
```

### Delivery record

```json
{
  "id": "del_1",
  "subscription_id": "sub_1",
  "event_id": "evt_1",
  "status": "failed",
  "attempt_count": 3,
  "max_attempts": 5,
  "last_status_code": 503,
  "next_retry_at": "2026-08-30T12:05:00Z",
  "created_at": "2026-08-30T12:00:00Z"
}
```
`status` is one of `pending`, `succeeded`, `failed` (will retry), `dead`
(exhausted retries).

### Signature header sent to the target URL

```
X-Webhook-Signature: sha256=6f1e2c...
```
Computed as `HMAC-SHA256(secret, raw_request_body)`, hex-encoded.

## 5. Constraints

- `target_url`: must be `http`/`https`, rejected otherwise (400).
- Retry schedule: exponential backoff, e.g. 1s, 5s, 25s, 125s, then dead
  after 5 total attempts (exact numbers configurable — document your
  choice).
- A delivery attempt "fails" on any non-2xx response or a timeout
  (recommend 10s timeout).
- Signing secret generated server-side on subscription creation, never
  accepted from the client.
- `POST /events` must return immediately (`202 Accepted`) — actual
  delivery happens asynchronously (background job/worker), not inline in
  the request handler.

## 6. Suggested Database Schema

```sql
CREATE TABLE subscriptions (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    target_url TEXT NOT NULL,
    event_types TEXT[] NOT NULL,
    secret VARCHAR(100) NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE events (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    type VARCHAR(100) NOT NULL,
    payload JSONB NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE deliveries (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    subscription_id UUID NOT NULL REFERENCES subscriptions(id) ON DELETE CASCADE,
    event_id UUID NOT NULL REFERENCES events(id) ON DELETE CASCADE,
    status VARCHAR(20) NOT NULL DEFAULT 'pending',
    attempt_count INTEGER NOT NULL DEFAULT 0,
    max_attempts INTEGER NOT NULL DEFAULT 5,
    last_status_code INTEGER,
    next_retry_at TIMESTAMPTZ,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE INDEX idx_deliveries_next_retry ON deliveries(status, next_retry_at);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Register subscription with valid URL | 201, `secret` returned in full |
| 2 | Register with invalid URL | 400 |
| 3 | Publish event matching 1 subscription | 202, `matched_subscriptions: 1`, a `pending` delivery created |
| 4 | Publish event matching 0 subscriptions | 202, `matched_subscriptions: 0`, no delivery created |
| 5 | Target responds 200 | Delivery status becomes `succeeded`, no retry scheduled |
| 6 | Target responds 500 | Delivery status `failed`, `attempt_count` incremented, `next_retry_at` set with backoff |
| 7 | Target fails on every attempt | After `max_attempts`, status becomes `dead` |
| 8 | Manually retry a `dead` delivery | Status resets to `pending`, a new attempt is made |
| 9 | Delivered payload's signature | Recomputing HMAC-SHA256 over the raw body with the subscription secret matches `X-Webhook-Signature` |
| 10 | List deliveries for a subscription | 200, paginated, ordered newest first |
| 11 | Delete a subscription | Subsequent event publishes no longer create deliveries for it |

## 8. Difficulty Level

🟠 Advanced — composes async background delivery, retry/backoff state
machine, HMAC signing, and dead-letter handling; requires reasoning about
failure modes and idempotency, matching the Advanced rubric in
`docs/difficulty-levels.md`.

## 9. Concepts Practiced

`background-jobs`, `error-handling`, `api-validation`,
`database-integration`, `system-design` (retry/backoff, dead-lettering)

## Stretch Goals (optional)

- Add `message-queues`: push events onto a real queue (RabbitMQ/SQS-style)
  instead of an in-process worker, for durability across restarts.
- Add `rate-limiting` per target URL so one slow endpoint can't starve
  delivery workers for everyone else.
- Add `observability`: expose per-subscription delivery success rate.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
