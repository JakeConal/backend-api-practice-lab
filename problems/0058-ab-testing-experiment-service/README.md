# 0058 - A/B Testing Experiment Service

> Difficulty: 🟠 Advanced

## 1. Problem Description

Run A/B experiments: deterministically bucket users into variants
(consistent hashing so the same user always lands in the same bucket for
a given experiment), track exposure and conversion events, and compute
per-variant conversion rates. Distinct from 0015 (feature flags gate
functionality) — this is about statistical experimentation and metrics.

## 2. Functional Requirements

- [ ] Create an experiment with variants and traffic split (e.g. 50/50, or weighted)
- [ ] Get a user's assigned variant for an experiment (deterministic —
      same user + experiment always returns the same variant, computed
      via hashing, not stored per-assignment necessarily, but must be consistent)
- [ ] Record an exposure event (user saw the experiment)
- [ ] Record a conversion event (user completed the target action)
- [ ] Get experiment results: per-variant exposure count, conversion
      count, conversion rate
- [ ] Stop an experiment (freezes further assignment, historical data preserved)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/experiments` | Create |
| GET | `/experiments/{id}/assignment?user_id=` | Get user's variant |
| POST | `/experiments/{id}/exposure` | Record exposure |
| POST | `/experiments/{id}/conversion` | Record conversion |
| GET | `/experiments/{id}/results` | Per-variant results |
| POST | `/experiments/{id}/stop` | Stop the experiment |

## 4. Request / Response Examples

### Assignment
```json
{ "user_id": "u1", "experiment_id": "exp1", "variant": "B" }
```

### Results
```json
{ "experiment_id": "exp1", "variants": [{ "variant": "A", "exposures": 500, "conversions": 45, "conversion_rate": 0.09 }, { "variant": "B", "exposures": 512, "conversions": 61, "conversion_rate": 0.1191 }] }
```

## 5. Constraints

- Assignment determinism: `hash(experiment_id + user_id) % 100` mapped
  into weighted variant buckets — same inputs always produce the same
  variant, verifiable by calling the assignment endpoint repeatedly.
- Traffic split weights must sum to 100; reject otherwise.
- A stopped experiment: assignment endpoint still returns the user's
  original variant (consistent for anyone already exposed), but no new
  exposure/conversion recording accepted after stop — document the exact
  behavior chosen.

## 6. Suggested Database Schema

```sql
CREATE TABLE experiments (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, variants JSONB NOT NULL, status VARCHAR(20) NOT NULL DEFAULT 'running');
CREATE TABLE experiment_events (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), experiment_id UUID NOT NULL, user_id VARCHAR(100) NOT NULL, variant VARCHAR(50) NOT NULL, event_type VARCHAR(20) NOT NULL, created_at TIMESTAMPTZ NOT NULL DEFAULT now());
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create with weights summing to 100 | 201 |
| 2 | Create with weights not summing to 100 | 400 |
| 3 | Get assignment for the same user repeatedly | Always the same variant |
| 4 | Get assignment for many different users | Roughly matches configured split (statistical, verify a large sample is within tolerance) |
| 5 | Record exposure + conversion | Reflected in results |
| 6 | Results conversion rate calculation | Matches `conversions / exposures` per variant |
| 7 | Record events after stopping the experiment | Rejected per documented behavior |

## 8. Difficulty Level

🟠 Advanced — deterministic hashing-based bucketing plus event aggregation and statistics.

## 9. Concepts Practiced

`system-design`, `api-validation`, `database-integration`, `observability`

## Stretch Goals (optional)

- Add statistical significance calculation (e.g. simple z-test) to the results endpoint.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
