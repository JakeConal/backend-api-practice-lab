# Difficulty Levels

Consistent difficulty rubric used across all problems, so the label on a
problem's README means the same thing every time.

## 🟢 Beginner

- Single resource, in-memory or single-table persistence.
- No auth, or trivial auth (API key header check).
- Standard CRUD + basic validation.
- Goal: learn the framework's routing/DI/serialization basics.
- Expected time: 1-3 hours per framework.

## 🟡 Intermediate

- Multiple related resources or one resource with real query complexity
  (pagination, filtering, sorting).
- Real database (Postgres/MySQL/SQLite) with a proper schema and migrations.
- Real auth (JWT, sessions, or OAuth2 password flow) and/or authorization
  (roles/ownership checks).
- Structured error handling with consistent error envelope.
- Expected time: 4-8 hours per framework.

## 🟠 Advanced

- Cross-cutting concerns: caching layer, rate limiting, background jobs,
  file storage, or a message queue.
- Multiple integrated components (DB + cache + queue, or DB + object
  storage).
- Meaningful failure-mode handling (retries, idempotency, timeouts).
- Expected time: 1-2 days per framework.

## 🔴 Expert / System Design

- Multi-service problems: service-to-service communication, event-driven
  architecture, or a scaled-down microservices system.
- Requires explicit tradeoff discussion in the README (consistency vs
  availability, sync vs async, etc.).
- Load/scale considerations documented even if not implemented (e.g. "how
  would this shard").
- Expected time: multi-day, may be a multi-service mini-repo of its own
  under one problem folder.

## Assigning difficulty

When writing a new problem README, pick the level whose bullets best match
the problem's *core* challenge — not the union of every optional stretch
goal. Stretch goals that would bump the difficulty up a tier should be
called out explicitly in the problem's "Stretch Goals" section rather than
baked into the base requirements.
