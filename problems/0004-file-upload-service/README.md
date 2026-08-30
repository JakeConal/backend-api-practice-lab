# 0004 - File Upload Service

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a file upload/download service: clients upload files via multipart
form data, the service validates and stores them (local disk or an
S3-compatible store like MinIO), and returns metadata + a retrievable URL.
Covers multipart handling, streaming large payloads, and storage
abstraction — concepts that don't come up in plain JSON CRUD work.

## 2. Functional Requirements

- [ ] Upload a file via `multipart/form-data`, return metadata (id, name,
      size, content type, download URL)
- [ ] Reject files exceeding a max size (e.g. 10 MB) with 413
- [ ] Reject disallowed content types (allow-list: images + PDFs, or
      document your own list) with 415
- [ ] Download a file by id, streamed with correct `Content-Type` and
      `Content-Disposition`
- [ ] List uploaded files (paginated) with metadata only
- [ ] Delete a file (removes from storage + metadata)
- [ ] Storage backend abstracted so local-disk and S3/MinIO are both
      pluggable (only one needs to be implemented; the abstraction matters
      more than covering both)

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| POST | `/files` | Upload a file (multipart) | No (or reuse 0002 auth as stretch) |
| GET | `/files` | List file metadata (paginated) | No |
| GET | `/files/{id}` | Get file metadata | No |
| GET | `/files/{id}/download` | Download the actual file content | No |
| DELETE | `/files/{id}` | Delete a file | No |

## 4. Request / Response Examples

### Upload

```http
POST /files
Content-Type: multipart/form-data; boundary=----X

------X
Content-Disposition: form-data; name="file"; filename="report.pdf"
Content-Type: application/pdf

<binary data>
------X--
```

`201 Created`:
```json
{
  "id": "3fa85f64-5717-4562-b3fc-2c963f66afa6",
  "filename": "report.pdf",
  "content_type": "application/pdf",
  "size_bytes": 245678,
  "download_url": "/files/3fa85f64-5717-4562-b3fc-2c963f66afa6/download",
  "uploaded_at": "2026-08-30T12:00:00Z"
}
```

### File too large

`413 Payload Too Large`:
```json
{
  "error": {
    "code": "FILE_TOO_LARGE",
    "message": "File exceeds the 10MB limit",
    "details": { "max_bytes": 10485760, "received_bytes": 15728640 }
  }
}
```

### Disallowed type

`415 Unsupported Media Type`:
```json
{
  "error": {
    "code": "UNSUPPORTED_FILE_TYPE",
    "message": "Content type application/x-msdownload is not allowed",
    "details": { "allowed": ["image/png", "image/jpeg", "application/pdf"] }
  }
}
```

## 5. Constraints

- Max file size: 10 MB (configurable via env var).
- Allowed content types: `image/png`, `image/jpeg`, `application/pdf`
  (document/extend the allow-list per implementation).
- Filenames sanitized before touching the filesystem (no path traversal —
  never trust the client-provided filename as a storage path).
- Stored filenames/keys must not collide — use the generated id, not the
  original filename, as the storage key.
- Download must stream, not buffer the whole file in memory, for files at
  the size limit.

## 6. Suggested Database Schema

```sql
CREATE TABLE files (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    filename VARCHAR(255) NOT NULL,
    content_type VARCHAR(100) NOT NULL,
    size_bytes BIGINT NOT NULL,
    storage_key VARCHAR(500) NOT NULL,
    uploaded_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Upload valid PNG under size limit | 201, correct metadata |
| 2 | Upload file over size limit | 413 |
| 3 | Upload disallowed content type (e.g. `.exe`) | 415 |
| 4 | Upload with no file part | 400 |
| 5 | Download existing file | 200, correct bytes + `Content-Type` header |
| 6 | Download unknown id | 404 |
| 7 | Get metadata for existing file | 200 |
| 8 | List files paginated | 200, metadata only (no binary content) |
| 9 | Delete then download | 204 on delete, 404 on subsequent download |
| 10 | Upload filename containing path traversal (`../../etc/passwd`) | Stored safely; stored key is never derived from raw filename |

## 8. Difficulty Level

🟡 Intermediate — multipart parsing, streaming I/O, storage abstraction,
and security-sensitive filename handling push this past beginner CRUD.

## 9. Concepts Practiced

`file-upload`, `streaming`, `api-validation`, `error-handling`,
`input-sanitization`

## Stretch Goals (optional)

- Swap local disk for MinIO/S3-compatible storage via the same interface.
- Add virus/malware scanning stub (`observability`-adjacent: log + reject).
- Add per-user ownership + `authorization` using the 0002 auth service.
- Generate signed, time-limited download URLs instead of open-by-id.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
