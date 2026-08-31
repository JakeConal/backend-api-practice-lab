# 0075 - QR Code Campaign Tracker

> Difficulty: 🟢 Beginner

## 1. Problem Description

Generate trackable QR codes that redirect to a destination URL (reusing
the redirect-shortener idea from 0005) while recording scan analytics
(timestamp, approximate device type from user agent) per QR code —
useful for marketing campaign tracking.

## 2. Functional Requirements

- [ ] Create a QR code: destination URL + campaign name, generates a
      short tracking code and a QR image
- [ ] Scanning/visiting the tracking URL records a scan event then redirects (302) to the destination
- [ ] Get scan analytics for a QR code: total scans, scans by day, rough device breakdown
- [ ] Deactivate a QR code (further scans return 410 Gone instead of redirecting)
- [ ] List all QR codes for a campaign

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/qr-codes` | Create |
| GET | `/qr-codes/{code}/image` | Get QR image (PNG) |
| GET | `/q/{code}` | Scan + redirect (public-facing) |
| GET | `/qr-codes/{code}/analytics` | Scan analytics |
| POST | `/qr-codes/{code}/deactivate` | Deactivate |
| GET | `/campaigns/{name}/qr-codes` | List by campaign |

## 4. Request / Response Examples

### Scan a deactivated code
`410 Gone`:
```json
{ "error": { "code": "QR_CODE_DEACTIVATED", "message": "This QR code has been deactivated", "details": {} } }
```

### Analytics
```json
{ "code": "qr_abc123", "total_scans": 342, "scans_by_day": [{ "date": "2026-08-29", "count": 120 }], "device_breakdown": { "mobile": 300, "desktop": 42 } }
```

## 5. Constraints

- Tracking code: short, URL-safe, unique.
- Scan recording must happen before redirect (not fire-and-forget async
  that could be lost) — but should not meaningfully delay the redirect response.
- Device breakdown: simple heuristic from `User-Agent` (mobile vs desktop), document the exact classification rule.

## 6. Suggested Database Schema

```sql
CREATE TABLE qr_codes (code VARCHAR(20) PRIMARY KEY, destination_url TEXT NOT NULL, campaign VARCHAR(100) NOT NULL, active BOOLEAN NOT NULL DEFAULT true);
CREATE TABLE qr_scans (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), code VARCHAR(20) NOT NULL, scanned_at TIMESTAMPTZ NOT NULL DEFAULT now(), device_type VARCHAR(20));
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a QR code | 201, code + image URL returned |
| 2 | Get the QR image | Valid PNG image bytes |
| 3 | Scan the tracking URL | 302 redirect to destination, scan recorded |
| 4 | Analytics after several scans | Correct total and per-day breakdown |
| 5 | Deactivate then scan | 410, no redirect |
| 6 | List by campaign | Only that campaign's codes returned |

## 8. Difficulty Level

🟢 Beginner — builds on 0005's redirect pattern plus binary image generation and simple analytics aggregation.

## 9. Concepts Practiced

`rest-fundamentals`, `observability`, `crud`, `database-integration`

## Stretch Goals (optional)

- Add geographic scan data via IP geolocation (mocked upstream).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
