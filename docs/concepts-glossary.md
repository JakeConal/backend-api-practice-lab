# Concepts Glossary

Tag vocabulary used in every problem README's "Concepts Practiced" section.
Keep tags from this list so problems are filterable/searchable consistently.
Add new tags here first before using them in a problem.

## Core REST / API Design
- `rest-fundamentals` — resource modeling, HTTP verbs/status codes, URI design
- `crud` — create/read/update/delete on one or more resources
- `pagination` — offset or cursor-based paging of collections
- `filtering-sorting` — query-param driven filtering/sorting
- `api-validation` — request payload/schema validation, 400 handling
- `error-handling` — consistent error envelope, exception mapping
- `openapi-spec` — designing/consuming an OpenAPI/Swagger contract
- `api-versioning` — URI/header-based versioning strategies
- `idempotency` — idempotency keys, safe retries

## Auth & Security
- `authentication` — verifying identity (JWT, sessions, API keys, OAuth2)
- `authorization` — RBAC/ABAC, ownership checks, scopes
- `rate-limiting` — token bucket / sliding window / fixed window limiting
- `input-sanitization` — preventing injection, XSS in API responses

## Data & Persistence
- `database-integration` — relational or document DB wiring, migrations
- `orm` — ORM/query builder usage (JPA/Hibernate, GORM, SQLAlchemy, TypeORM)
- `transactions` — multi-step DB consistency
- `caching` — read-through/write-through cache, TTLs, invalidation
- `full-text-search` — search indexing/query

## File & Media
- `file-upload` — multipart upload handling, storage (local/S3-compatible)
- `streaming` — chunked/streamed request or response bodies

## Async & Scale
- `background-jobs` — queued/scheduled async work (workers, cron)
- `message-queues` — pub/sub or point-to-point messaging (RabbitMQ/Kafka/NATS)
- `websockets` — bidirectional real-time connections
- `event-driven` — event sourcing / eventual consistency patterns
- `concurrency` — parallel/concurrent execution correctness (races, locking, worker pools)

## Systems & Architecture
- `microservices-communication` — service-to-service sync/async calls
- `service-discovery` — registry/discovery patterns
- `system-design` — capacity/tradeoff reasoning, scaling strategy
- `observability` — logging, metrics, tracing, health checks
- `testing` — unit/integration/contract test practices
- `containerization` — Docker/Compose packaging

## Adding a new tag

Add it to the relevant section above with a one-line definition before using
it in a problem README, so the glossary always stays the single source of
truth for what a tag means.
