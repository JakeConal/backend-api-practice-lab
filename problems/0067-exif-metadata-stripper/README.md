# 0067 - EXIF Metadata Stripper

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Upload an image, strip privacy-sensitive EXIF metadata (GPS location,
camera serial, timestamps) before storing/serving it, while optionally
preserving non-sensitive metadata (orientation, color profile) needed
for correct rendering.

## 2. Functional Requirements

- [ ] Upload an image (multipart), server strips sensitive EXIF fields before storage
- [ ] Get the stored (stripped) image
- [ ] Get a report of what metadata was found and what was removed vs kept
- [ ] Support configurable strip profiles: `strict` (remove all EXIF) vs `privacy` (remove only GPS + serial + timestamps, keep orientation/color profile)
- [ ] Reject non-image files with a clear error

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/images?profile=privacy` | Upload, strip, store |
| GET | `/images/{id}` | Get stripped image |
| GET | `/images/{id}/metadata-report` | What was removed/kept |

## 4. Request / Response Examples

### Metadata report
```json
{ "image_id": "img_1", "original_had_gps": true, "removed_fields": ["GPSLatitude", "GPSLongitude", "CameraSerialNumber", "DateTimeOriginal"], "kept_fields": ["Orientation", "ColorSpace"] }
```

### Non-image upload
`400 Bad Request`: `{ "error": { "code": "NOT_AN_IMAGE", "message": "Uploaded file is not a supported image format", "details": {} } }`

## 5. Constraints

- `strict` profile: all EXIF fields removed, including orientation (image itself must be re-oriented pixel-wise if needed, or documented as a known limitation).
- `privacy` profile: exact field list to strip must be documented (at minimum: all `GPS*` tags, `CameraSerialNumber`, `DateTimeOriginal`, `DateTimeDigitized`).
- Max upload size: e.g. 10MB; oversized uploads rejected with 413.
- Supported formats: JPEG, PNG (PNG has minimal EXIF but still test the path).

## 6. Suggested Database Schema

```sql
CREATE TABLE images (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), storage_path TEXT NOT NULL, profile_used VARCHAR(20) NOT NULL, removed_fields TEXT[] NOT NULL, kept_fields TEXT[] NOT NULL, original_had_gps BOOLEAN NOT NULL DEFAULT false);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Upload a JPEG with GPS EXIF data, `privacy` profile | GPS fields removed, orientation kept, verify by re-reading stored file's EXIF |
| 2 | Upload with `strict` profile | All EXIF fields removed |
| 3 | Upload a non-image file (e.g. .txt renamed .jpg) | 400, content-sniffed not just extension-checked |
| 4 | Upload exceeding max size | 413 |
| 5 | Metadata report for a processed image | Accurately lists removed vs kept fields |
| 6 | Upload an image with no EXIF at all | Succeeds, report shows empty removed/kept lists |

## 8. Difficulty Level

🟡 Intermediate — binary file processing (EXIF parsing/stripping) plus content-type validation beyond trusting the extension.

## 9. Concepts Practiced

`file-upload`, `input-sanitization`, `api-validation`

## Stretch Goals (optional)

- Add image re-compression/resizing alongside metadata stripping.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
