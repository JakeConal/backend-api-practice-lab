# 0026 - Geospatial Nearby Search

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Build a "find nearby places" API: given a lat/lng and radius, return
points of interest sorted by distance, using real geospatial querying
(PostGIS, or a geohash/bounding-box approach) rather than computing
distance for every row in application code. This is the backend behind
"restaurants near me" style features.

## 2. Functional Requirements

- [ ] Create a place with `name`, `category`, `lat`, `lng`
- [ ] `GET /places/nearby?lat=...&lng=...&radius_km=...` returns places
      within the radius, sorted nearest-first, each including its
      computed `distance_km`
- [ ] Combine nearby search with a category filter
- [ ] Paginate nearby results
- [ ] Get a single place by id
- [ ] Reject invalid coordinates (`lat` outside ±90, `lng` outside ±180)

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/places` | Create a place |
| GET | `/places/{id}` | Get one place |
| GET | `/places/nearby` | Search places within a radius, sorted by distance |

## 4. Request / Response Examples

### Nearby search

```http
GET /places/nearby?lat=40.7128&lng=-74.0060&radius_km=5&category=cafe&page=1&page_size=10
```

`200 OK`:
```json
{
  "items": [
    { "id": "p1", "name": "Corner Cafe", "category": "cafe", "lat": 40.715, "lng": -74.004, "distance_km": 0.42 }
  ],
  "page": 1, "page_size": 10, "total": 1
}
```

### Invalid coordinates

`400 Bad Request`:
```json
{ "error": { "code": "VALIDATION_ERROR", "message": "lat must be between -90 and 90", "details": { "lat": 200 } } }
```

## 5. Constraints

- `lat`: -90 to 90. `lng`: -180 to 180. `radius_km`: positive, max 100 for
  this problem (avoid unbounded planet-wide scans).
- Results must be sorted by actual great-circle (or PostGIS-computed)
  distance, not a naive bounding-box approximation left unsorted.
- Use a real spatial index (PostGIS `GIST` on a `geography`/`geometry`
  column, or an equivalent bounding-box + haversine approach if not using
  PostGIS) — document your choice; a full-table-scan haversine
  computation over every row is acceptable functionally for this
  problem's scale but should be noted as the naive approach if that's
  what you implement.

## 6. Suggested Database Schema

```sql
-- With PostGIS:
CREATE EXTENSION IF NOT EXISTS postgis;
CREATE TABLE places (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    name VARCHAR(255) NOT NULL,
    category VARCHAR(100) NOT NULL,
    location GEOGRAPHY(Point, 4326) NOT NULL
);
CREATE INDEX idx_places_location ON places USING GIST(location);
-- Query: ORDER BY location <-> ST_MakePoint(:lng, :lat)::geography
--        WHERE ST_DWithin(location, ST_MakePoint(:lng, :lat)::geography, :radius_m)
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a place | 201 |
| 2 | Nearby search finds places within radius | Only places within `radius_km` returned |
| 3 | Nearby search excludes places outside radius | Verified with a fixture placed just beyond the radius |
| 4 | Results sorted nearest-first | `distance_km` strictly non-decreasing across `items` |
| 5 | Nearby search combined with category filter | Only matching category within radius |
| 6 | Invalid `lat`/`lng` | 400 |
| 7 | Pagination of nearby results | Page 2 returns the correct next slice, still distance-sorted |
| 8 | No places within radius | 200, `items: []`, `total: 0` |

## 8. Difficulty Level

🟡 Intermediate — requires real geospatial querying/indexing and
distance-based sorting, but is otherwise a filtered/paginated list
endpoint like problem 0003.

## 9. Concepts Practiced

`database-integration`, `filtering-sorting`, `pagination`, `api-validation`

## Stretch Goals (optional)

- Add `caching` for popular lat/lng+radius+category combinations.
- Support polygon/bounding-box search in addition to radius.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
