# AGENTS.md

Instructions for AI coding agents (Claude Code, Codex, Copilot, etc.)
working in this repository. Read this before adding, editing, or
implementing anything here.

## What this repo is

A problem-first backend/API practice lab (LeetCode-style). Problems live
in `problems/NNNN-slug/`, each with a `README.md` spec and an
`openapi.yaml` contract. Framework code lives under
`problems/NNNN-slug/implementations/<framework>/`. Full rationale and
structure: see the root `README.md`.

## Task: Add a new practice problem (including "add a random problem")

When asked to add a new problem — with a specific topic, or "give me a
random one" / "surprise me" / "generate the next challenge" — follow this
procedure exactly.

### 1. Resolve the problem number and slug

```bash
ls problems/
```
Take the highest existing `NNNN`, add 1, zero-pad to 4 digits. **Never**
reuse or renumber a number, even if a problem was later deleted.

If the user didn't give a topic, pick or invent one that:
- Isn't already covered by an existing `problems/*` slug.
- Doesn't repeat the same primary concept tag or difficulty tier as the
  immediately preceding 1-2 problems (aim for variety across
  `docs/concepts-glossary.md` categories: REST/CRUD, auth, data/caching,
  files, async/scale, systems).
- Is concrete enough to spec (a named system: "rate-limited URL
  shortener", not a vague theme: "do something with rate limiting").

Good candidate topics not yet in `problems/` (pick or riff on these, or
invent your own of similar scope):
- Comment/reply system with nested threads (pagination + recursion)
- Event booking system with seat holds (concurrency, optimistic locking)
- Multi-tenant notes API with soft delete + audit log
- Webhook delivery service (retries, backoff, signature verification)
- Real-time order status tracker (WebSockets)
- Inventory reservation with distributed lock (Redis) under high concurrency
- Scheduled report generator (background jobs / cron-style workers)
- Chat message fanout via a message queue (pub/sub, at-least-once delivery)
- API gateway/BFF aggregating two upstream services (microservices comms)
- Feature-flag service with per-user targeting rules
- Job queue with priorities + dead-letter handling
- Social feed with fan-out-on-write vs fan-out-on-read tradeoff (system design)

### 2. Scaffold it

```bash
./scripts/new_problem.sh <NNNN> <kebab-case-slug>
```
This copies `templates/problem-README-template.md` and
`templates/openapi-template.yaml` into `problems/<NNNN-slug>/`.

### 3. Fully author the README — no placeholders left

Rewrite `problems/<NNNN-slug>/README.md` completely, matching the depth of
existing problems 0001-0005. Required sections, in order: Problem
Description, Functional Requirements, API Endpoints, Request/Response
Examples, Constraints, Suggested Database Schema (omit if not needed),
Test Cases (aim for 8-12 covering happy path + edge cases + auth/permission
cases where relevant), Difficulty Level, Concepts Practiced, plus Stretch
Goals and an Implementations status table (all frameworks ⬜ not started).

- Difficulty: assign per the rubric in `docs/difficulty-levels.md` — match
  the problem's *core* challenge, don't inflate for optional stretch goals.
- Concepts: use tags only from `docs/concepts-glossary.md`. If a genuinely
  new concept is needed, add it to the glossary first with a one-line
  definition, then use it.

### 4. Fully author the OpenAPI contract

Rewrite `problems/<NNNN-slug>/openapi.yaml` to match the endpoints in the
README. Reuse the shared conventions from `docs/api-spec-guidelines.md`:
error envelope (`{"error": {"code","message","details"}}`), pagination
envelope (`{"items","page","page_size","total"}`), UUIDv4 IDs, ISO 8601 UTC
timestamps — unless the problem's Constraints section explicitly says
otherwise.

Validate it:
```bash
npx --yes @redocly/cli lint problems/<NNNN-slug>/openapi.yaml
```
Fix real structural errors. Style warnings (missing `operationId`, no
global `security` scheme, etc.) are acceptable to leave as-is.

If the problem isn't REST-shaped (pure WebSocket, pure worker/queue
consumer), delete `openapi.yaml` and say so explicitly in the README
instead of forcing a fake REST contract onto it.

### 5. Update tracking files

- Add a row to the table in `docs/progress-tracker.md` (all frameworks ⬜).
- If new concept tags were introduced, add them as unchecked items under
  "Concepts coverage" in the same file.

### 6. Commit

One small commit for the new problem:
```bash
git add -A && git commit -m "Add problem <NNNN>: <short title>"
```
No task/milestone index numbers in the message beyond the problem's own
`NNNN` — that number is the identifier, not a sprint/milestone marker.

### 7. Report back concisely

State: number, slug, difficulty, concept tags, one-line summary, and the
path. Don't paste the full README back into chat unless asked.

## Guardrails (apply to all tasks in this repo, not just adding problems)

- Never overwrite an existing `problems/*` folder — always a new number.
- Don't force every problem into every framework — README implementation
  tables default to ⬜ (not started) across the board; only mark a
  framework in progress/done when actually implementing it.
- Keep each framework implementation independent and self-contained (own
  deps, own Dockerfile, own tests) — never share runtime code between
  `implementations/<framework>/` folders.
- Don't add decorative logging/echo/banner noise to scripts — functional
  changes only.
- Follow the per-framework "Project Initialization" + "Pre-implementation
  checklist" in `templates/frameworks/<name>/README.md` before writing any
  real business logic for an implementation.
