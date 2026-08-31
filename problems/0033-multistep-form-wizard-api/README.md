# 0033 - Multi-Step Form Wizard API

> Difficulty: 🟢 Beginner

## 1. Problem Description

Build the backend for a multi-step onboarding/checkout-style form wizard:
a session tracks progress across several steps, each step's data is saved
independently, the client can move forward/backward, and the wizard is
only "complete" once every required step has valid data. Practices
modeling stateful, partially-filled resources — a good beginner-adjacent
problem after the CRUD basics.

## 2. Functional Requirements

- [ ] Start a wizard session (defines a fixed sequence of steps, e.g.
      `profile → address → preferences → review`)
- [ ] Submit data for a specific step; validated against that step's own
      schema
- [ ] Get the session's current state: which steps are complete, current
      data for each, and which step the user is on
- [ ] Navigate to a specific step (only allowed if all prior required
      steps are complete, or allow free navigation — document your choice)
- [ ] Complete the wizard: only allowed once every required step has
      valid data; produces a final combined result
- [ ] Abandon/reset a session

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/wizards` | Start a new wizard session |
| GET | `/wizards/{id}` | Get session state |
| PUT | `/wizards/{id}/steps/{stepName}` | Submit data for a step |
| POST | `/wizards/{id}/complete` | Finalize the wizard |
| DELETE | `/wizards/{id}` | Abandon the session |

## 4. Request / Response Examples

### Submit a step

```http
PUT /wizards/w1/steps/profile
{ "first_name": "Alice", "last_name": "Smith" }
```
`200 OK`:
```json
{ "step": "profile", "complete": true, "data": { "first_name": "Alice", "last_name": "Smith" } }
```

### Session state

```json
{
  "id": "w1",
  "current_step": "address",
  "steps": {
    "profile": { "complete": true, "data": { "first_name": "Alice", "last_name": "Smith" } },
    "address": { "complete": false, "data": null },
    "preferences": { "complete": false, "data": null },
    "review": { "complete": false, "data": null }
  }
}
```

### Complete before all steps done

`409 Conflict`:
```json
{ "error": { "code": "WIZARD_INCOMPLETE", "message": "Steps address, preferences are not complete", "details": { "missing": ["address", "preferences"] } } }
```

## 5. Constraints

- Step sequence and each step's schema fixed for this problem (define
  something simple: `profile`, `address`, `preferences`, `review`).
- Submitting a step never affects other steps' completion state.
- `complete` requires every non-optional step to have passed its own
  validation.

## 6. Suggested Database Schema

```sql
CREATE TABLE wizard_sessions (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), current_step VARCHAR(50), created_at TIMESTAMPTZ NOT NULL DEFAULT now());
CREATE TABLE wizard_steps (
    session_id UUID NOT NULL REFERENCES wizard_sessions(id),
    step_name VARCHAR(50) NOT NULL,
    complete BOOLEAN NOT NULL DEFAULT false,
    data JSONB,
    PRIMARY KEY (session_id, step_name)
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Start a session | 201, all steps incomplete |
| 2 | Submit valid data for a step | 200, that step's `complete: true` |
| 3 | Submit invalid data for a step | 400, step remains incomplete |
| 4 | Get session state mid-progress | Reflects exactly which steps are complete |
| 5 | Complete with steps missing | 409, lists missing steps |
| 6 | Complete with all steps done | 200, final combined result |
| 7 | Abandon a session | Subsequent get returns 404 |

## 8. Difficulty Level

🟢 Beginner — no auth, no external infra; the exercise is purely modeling
a stateful multi-part resource and per-step validation cleanly.

## 9. Concepts Practiced

`crud`, `api-validation`, `error-handling`, `database-integration`

## Stretch Goals (optional)

- Make step schemas configurable at wizard-session-start time instead of
  hardcoded.
- Add step-level `optional` flag.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
