# 0023 - Event-Sourced Bank Ledger

> Difficulty: 🔴 Expert / System Design

## 1. Problem Description

Build a bank account ledger using **event sourcing**: an account's
balance is never stored directly — it's derived by replaying an
append-only log of transaction events (`deposited`, `withdrawn`,
`transferred`). This problem exists to practice the event-sourcing
pattern itself: append-only storage, deriving current state by folding
events, and snapshotting for performance, rather than typical CRUD-on-a-
balance-column.

## 2. Functional Requirements

- [ ] Open an account (an `AccountOpened` event)
- [ ] Deposit / withdraw (append `Deposited`/`Withdrawn` events); reject
      withdrawals that would overdraw, computed by replaying/folding
      events, not a cached balance column
- [ ] Transfer between two accounts atomically (either both sides'
      events are appended, or neither)
- [ ] Get current balance: derived by folding all events for that account
- [ ] Get full transaction history (the event log itself) for an account
- [ ] Implement periodic **snapshotting**: after N events, persist a
      snapshot of the derived balance so replay doesn't have to fold from
      event #1 every time — verify balance reads stay correct with and
      without using the snapshot shortcut

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/accounts` | Open an account |
| GET | `/accounts/{id}/balance` | Get current balance (derived) |
| GET | `/accounts/{id}/events` | Get full event history (paginated) |
| POST | `/accounts/{id}/deposit` | Append a deposit event |
| POST | `/accounts/{id}/withdraw` | Append a withdrawal event (rejected if overdraft) |
| POST | `/transfers` | Atomic transfer between two accounts |

## 4. Request / Response Examples

### Deposit

`201 Created`:
```json
{ "event_id": "evt_1", "account_id": "acc_1", "type": "Deposited", "amount_cents": 5000, "at": "2026-08-30T12:00:00Z" }
```

### Balance

`200 OK`:
```json
{ "account_id": "acc_1", "balance_cents": 5000, "as_of_event_seq": 1 }
```

### Overdraft rejected

`409 Conflict`:
```json
{ "error": { "code": "INSUFFICIENT_FUNDS", "message": "Balance 5000 insufficient for withdrawal of 10000", "details": {} } }
```

## 5. Constraints

- Events are append-only — never updated or deleted, even to "correct" a
  mistake (a correction is its own new event, e.g. a reversing entry).
- Every event has a strictly increasing per-account sequence number.
- Transfer must be atomic across both accounts' event streams — a crash
  mid-transfer must never leave only one side's event appended.
- Balance derivation: fold from the most recent snapshot ≤ requested
  point, plus any events after it — not always from event #1.

## 6. Suggested Database Schema

```sql
CREATE TABLE accounts (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), created_at TIMESTAMPTZ NOT NULL DEFAULT now());
CREATE TABLE account_events (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    account_id UUID NOT NULL REFERENCES accounts(id),
    seq INTEGER NOT NULL,
    type VARCHAR(30) NOT NULL, -- AccountOpened|Deposited|Withdrawn|TransferOut|TransferIn
    amount_cents BIGINT,
    metadata JSONB,
    at TIMESTAMPTZ NOT NULL DEFAULT now(),
    UNIQUE (account_id, seq)
);
CREATE TABLE account_snapshots (
    account_id UUID NOT NULL REFERENCES accounts(id),
    as_of_seq INTEGER NOT NULL,
    balance_cents BIGINT NOT NULL,
    PRIMARY KEY (account_id, as_of_seq)
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Open account, deposit, get balance | Balance reflects deposit |
| 2 | Withdraw more than balance | 409, no event appended |
| 3 | Transfer between two accounts | Both accounts' balances update atomically |
| 4 | Simulated crash mid-transfer (test injects failure between the two appends) | Neither side's event is committed (verified via events endpoint) |
| 5 | Get event history | Full ordered event log returned |
| 6 | After a snapshot is taken, balance read still correct | Matches full-replay-from-scratch computation |
| 7 | High event count (100+) | Balance read is fast via snapshot shortcut (documented performance reasoning, not necessarily benchmarked) |

## 8. Difficulty Level

🔴 Expert / System Design — requires implementing and reasoning about the
event-sourcing pattern itself (append-only log, derived state, atomic
multi-stream writes, snapshotting) rather than any single feature.

## 9. Concepts Practiced

`event-driven`, `transactions`, `database-integration`, `system-design`

## Stretch Goals (optional)

- Add idempotent event append via a client-supplied event id (reuse 0018's pattern).
- Publish events to a queue for downstream consumers (reuse 0020's broker pattern).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
