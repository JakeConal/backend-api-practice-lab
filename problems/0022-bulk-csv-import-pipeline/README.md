# 0022 - Bulk CSV Import Pipeline

> Difficulty: 🟠 Advanced

## 1. Problem Description

Build an endpoint that accepts a large CSV upload (e.g. thousands of
product rows), validates and imports rows asynchronously, and reports
per-row success/failure — rather than an all-or-nothing atomic import.
This is the classic "bulk data ingestion" problem: streaming large files,
partial success semantics, and progress reporting.

## 2. Functional Requirements

- [ ] Upload a CSV file; the import runs asynchronously (background job),
      not inline in the request
- [ ] Poll import status: `pending → processing → completed`, with counts
      of rows processed/succeeded/failed so far
- [ ] Each row is validated independently — one bad row does not abort
      the whole import
- [ ] Get a report of failed rows with the specific validation error per row
- [ ] Successfully imported rows are visible via a normal resource listing
      endpoint as soon as they're committed (not only after the whole
      file finishes)
- [ ] Support re-uploading a corrected CSV containing only the previously
      failed rows

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/imports` | Upload a CSV file (multipart) |
| GET | `/imports/{id}` | Get import status + counts |
| GET | `/imports/{id}/errors` | Get paginated list of row failures |
| GET | `/products` | List successfully imported products (reused listing endpoint) |

## 4. Request / Response Examples

### Upload

`202 Accepted`:
```json
{ "id": "imp_1", "status": "processing", "total_rows": 0, "processed": 0, "succeeded": 0, "failed": 0 }
```
(`total_rows` populated once the file has been fully read/counted.)

### Poll status

`200 OK`:
```json
{ "id": "imp_1", "status": "completed", "total_rows": 500, "processed": 500, "succeeded": 487, "failed": 13 }
```

### Row error

```json
{ "row_number": 42, "raw_row": "widget,,19.99", "error": "name is required" }
```

## 5. Constraints

- CSV columns fixed per this problem: `name,category,price` — reject the
  whole upload with 400 if the header doesn't match, before any row
  processing starts.
- Max file size: 10MB.
- Processing must stream the file rather than loading it entirely into
  memory (relevant at scale — verify your implementation doesn't buffer
  the whole file for large inputs).
- Row-level failures never abort the import; only structurally invalid
  files (wrong header, not CSV at all) are rejected outright.

## 6. Suggested Database Schema

```sql
CREATE TABLE imports (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    status VARCHAR(20) NOT NULL DEFAULT 'processing',
    total_rows INTEGER, processed INTEGER DEFAULT 0,
    succeeded INTEGER DEFAULT 0, failed INTEGER DEFAULT 0,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE TABLE import_row_errors (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    import_id UUID NOT NULL REFERENCES imports(id),
    row_number INTEGER NOT NULL,
    raw_row TEXT NOT NULL,
    error TEXT NOT NULL
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Upload valid CSV | 202, eventually `status: "completed"`, `succeeded` matches row count |
| 2 | Upload CSV with wrong header | 400, no rows processed |
| 3 | Upload CSV with some invalid rows (missing name, negative price) | Valid rows succeed, invalid rows appear in `/errors` with correct messages |
| 4 | Poll mid-processing | `status: "processing"`, `processed` increasing on repeated polls |
| 5 | Products from a completed import appear in `/products` | Verified count matches `succeeded` |
| 6 | Upload a 10MB+ file | 413 |
| 7 | Get errors for an import with no failures | 200, empty list |

## 8. Difficulty Level

🟠 Advanced — streaming parse, async partial-success processing, and
per-row error reporting compose several concerns beyond typical CRUD.

## 9. Concepts Practiced

`file-upload`, `streaming`, `background-jobs`, `api-validation`,
`error-handling`, `database-integration`

## Stretch Goals (optional)

- Move row processing onto the priority job queue (0009).
- Add a dry-run mode that validates without committing.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
