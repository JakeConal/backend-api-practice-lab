# 0057 - Support Ticket System

> Difficulty: 🟡 Intermediate

## 1. Problem Description

A customer support ticketing system: tickets flow through statuses, are
assigned to agents, support threaded replies (customer + internal
agent-only notes), and enforce SLA-based priority escalation.

## 2. Functional Requirements

- [ ] Create a ticket (subject, body, priority, customer id)
- [ ] Add a reply (customer-visible or internal-only note)
- [ ] Assign/reassign a ticket to an agent
- [ ] Change status: `open` → `pending` → `resolved` → `closed` (with valid transition rules)
- [ ] List tickets filterable by status/assignee/priority, paginated
- [ ] Auto-escalate priority if unresolved past an SLA threshold (background job)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/tickets` | Create |
| GET | `/tickets` | List, filterable, paginated |
| GET | `/tickets/{id}` | Get with reply thread |
| POST | `/tickets/{id}/replies` | Add a reply |
| PATCH | `/tickets/{id}/assign` | Assign to agent |
| PATCH | `/tickets/{id}/status` | Change status |

## 4. Request / Response Examples

### Reply with internal flag
```json
{ "body": "Checked logs, escalating to infra", "internal": true, "author_id": "agent_1" }
```

### List filtered
```
GET /tickets?status=open&priority=high&page=1&page_size=20
```

## 5. Constraints

- Internal notes never appear in customer-facing views (filter server-side, not just client-side).
- Valid status transitions only: `closed` tickets cannot be replied to without reopening first (`closed` → `open` explicit transition).
- SLA escalation thresholds: e.g. `high` unresolved > 4h → escalate to `urgent`; document exact thresholds used.

## 6. Suggested Database Schema

```sql
CREATE TABLE tickets (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), subject VARCHAR(255) NOT NULL, customer_id VARCHAR(100) NOT NULL, assignee_id VARCHAR(100), priority VARCHAR(20) NOT NULL DEFAULT 'normal', status VARCHAR(20) NOT NULL DEFAULT 'open', created_at TIMESTAMPTZ NOT NULL DEFAULT now());
CREATE TABLE ticket_replies (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), ticket_id UUID NOT NULL REFERENCES tickets(id), author_id VARCHAR(100) NOT NULL, body TEXT NOT NULL, internal BOOLEAN NOT NULL DEFAULT false, created_at TIMESTAMPTZ NOT NULL DEFAULT now());
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a ticket | 201, status `open` |
| 2 | Add a customer-visible reply | Appears in customer view |
| 3 | Add an internal note | Hidden from customer-facing view, visible to agents |
| 4 | Assign to an agent | Reflected in ticket |
| 5 | Reply on a closed ticket without reopening | Rejected |
| 6 | List filtered by status+priority | Only matching tickets returned |
| 7 | SLA breach simulation | Priority auto-escalates via background job |

## 8. Difficulty Level

🟡 Intermediate — role-based visibility (internal vs customer) plus a status state machine and background SLA logic.

## 9. Concepts Practiced

`crud`, `pagination`, `filtering-sorting`, `authorization`, `background-jobs`

## Stretch Goals (optional)

- Add canned-response templates and per-agent ticket load balancing on assignment.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
