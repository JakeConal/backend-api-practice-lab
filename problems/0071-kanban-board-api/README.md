# 0071 - Kanban Board API

> Difficulty: 🟢 Beginner

## 1. Problem Description

A Trello-style kanban board backend: boards contain ordered columns,
columns contain ordered cards, and cards can be moved between/within
columns with correct position reordering — the classic "ordered list
reordering" exercise.

## 2. Functional Requirements

- [ ] Create a board with initial columns
- [ ] Create a card in a column (appended to the end by default)
- [ ] Move a card to a specific position within the same column
- [ ] Move a card to a different column at a specific position
- [ ] Reorder columns themselves
- [ ] Get a board with all columns and cards in correct order

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/boards` | Create with columns |
| POST | `/boards/{id}/columns/{colId}/cards` | Create a card |
| PATCH | `/cards/{id}/move` | Move card (column + position) |
| PATCH | `/boards/{id}/columns/reorder` | Reorder columns |
| GET | `/boards/{id}` | Full board with ordered contents |

## 4. Request / Response Examples

### Move card
```json
{ "target_column_id": "col2", "position": 0 }
```
Moves the card to the top of `col2`; all other cards in both the
source and target columns shift position accordingly.

## 5. Constraints

- Positions are 0-indexed and contiguous within a column at all times
  (no gaps) — every move operation re-normalizes affected columns'
  positions.
- Moving a card within the same column to a later position correctly
  shifts intervening cards up by one, not just swaps two cards.
- Column reorder: full replacement of column order (list of column ids in new order), validated to contain exactly the board's existing columns.

## 6. Suggested Database Schema

```sql
CREATE TABLE boards (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL);
CREATE TABLE columns (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), board_id UUID NOT NULL REFERENCES boards(id), name VARCHAR(255) NOT NULL, position INTEGER NOT NULL);
CREATE TABLE cards (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), column_id UUID NOT NULL REFERENCES columns(id), title VARCHAR(255) NOT NULL, position INTEGER NOT NULL);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a board with 3 columns | Columns in correct initial order |
| 2 | Add a card | Appended at the end of its column |
| 3 | Move a card within its column to position 0 | Card now first, others shifted +1 |
| 4 | Move a card to a different column at position 1 | Removed from source (source re-normalized), inserted in target at correct index |
| 5 | Reorder columns | New order reflected on board fetch |
| 6 | Reorder columns with a mismatched id list | 400 |
| 7 | Get full board | Columns and cards both in correct, contiguous position order |

## 8. Difficulty Level

🟢 Beginner — no external infra, but genuine positional-reordering logic to get right.

## 9. Concepts Practiced

`crud`, `api-validation`, `database-integration`

## Stretch Goals (optional)

- Add card labels/assignees and filtering the board view by them.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
