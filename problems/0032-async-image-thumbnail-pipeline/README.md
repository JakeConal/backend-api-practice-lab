# 0032 - Async Image Thumbnail Pipeline

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Extend basic file upload (problem 0004) with asynchronous image
processing: upload an image, and a background worker generates multiple
thumbnail sizes without blocking the upload response. Combines
`file-upload` with `background-jobs` — a very common real pipeline
(user avatars, product photos, etc.).

## 2. Functional Requirements

- [ ] Upload an image (multipart) — returns immediately with the original
      stored and a `processing` status for thumbnails
- [ ] Background job generates thumbnails at fixed sizes (e.g. 64x64,
      256x256) from the original
- [ ] Poll the image's processing status; once `completed`, thumbnail URLs
      are available
- [ ] Download the original or any specific thumbnail size
- [ ] Reject non-image uploads (wrong content-type) before any processing starts
- [ ] Reject uploads whose declared dimensions/filesize would make
      thumbnailing unreasonably expensive (e.g. max original dimensions)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/images` | Upload an image |
| GET | `/images/{id}` | Get processing status + thumbnail URLs |
| GET | `/images/{id}/original` | Download the original |
| GET | `/images/{id}/thumbnail/{size}` | Download a specific thumbnail size |

## 4. Request / Response Examples

### Upload

`202 Accepted`:
```json
{ "id": "img_1", "status": "processing", "original_url": "/images/img_1/original" }
```

### Poll status

`200 OK`:
```json
{
  "id": "img_1",
  "status": "completed",
  "original_url": "/images/img_1/original",
  "thumbnails": { "64": "/images/img_1/thumbnail/64", "256": "/images/img_1/thumbnail/256" }
}
```

### Invalid content type

`415 Unsupported Media Type`:
```json
{ "error": { "code": "UNSUPPORTED_FILE_TYPE", "message": "Only image/png and image/jpeg are supported", "details": {} } }
```

## 5. Constraints

- Allowed types: `image/png`, `image/jpeg`. Max original file size: 10MB.
- Thumbnail sizes: fixed set (e.g. 64, 256) — document if configurable.
- Aspect ratio preserved when thumbnailing (no stretching/distortion) —
  cropped or letterboxed, your choice, documented.
- Requesting a thumbnail before processing completes: 409, not a 404 or a
  blocking wait.

## 6. Suggested Database Schema

```sql
CREATE TABLE images (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    original_path TEXT NOT NULL,
    content_type VARCHAR(50) NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'processing', -- processing|completed|failed
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
CREATE TABLE image_thumbnails (
    image_id UUID NOT NULL REFERENCES images(id),
    size INTEGER NOT NULL,
    path TEXT NOT NULL,
    PRIMARY KEY (image_id, size)
);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Upload a valid PNG | 202, `status: "processing"` |
| 2 | Poll until completed | `status: "completed"`, both thumbnail sizes present |
| 3 | Download original | Correct bytes/content-type |
| 4 | Download a thumbnail after completion | Correctly resized image returned |
| 5 | Download a thumbnail before completion | 409 |
| 6 | Upload a non-image file (e.g. `.txt`) | 415, no processing job created |
| 7 | Upload exceeding max size | 413 |

## 8. Difficulty Level

🟡 Intermediate — combines multipart upload with async background
processing and multiple derived-artifact URLs; no external infra beyond
an image library.

## 9. Concepts Practiced

`file-upload`, `background-jobs`, `api-validation`, `error-handling`,
`streaming`

## Stretch Goals (optional)

- Move to problem 0009's job queue instead of an ad-hoc worker.
- Support additional formats (WebP) or on-the-fly custom sizes via query params.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
