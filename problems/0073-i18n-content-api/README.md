# 0073 - i18n Content API

> Difficulty: 🟢 Beginner

## 1. Problem Description

Serve translated content (e.g. product descriptions, UI strings) via
`Accept-Language` negotiation with graceful fallback to a default
locale when a translation is missing — the standard REST i18n content
pattern.

## 2. Functional Requirements

- [ ] Store content keyed by (resource id, locale)
- [ ] Get a resource, resolving locale via `Accept-Language` header
      (with quality values, e.g. `en-US,en;q=0.9,fr;q=0.5`)
- [ ] Fallback: if the exact requested locale isn't available, fall back
      to the base language (e.g. `fr-CA` missing falls back to `fr`),
      then to the configured default locale, never a 404 for missing translation
- [ ] Explicit locale override via `?locale=` query param (takes precedence over header)
- [ ] List which locales are available for a given resource
- [ ] Upsert a translation for a resource+locale

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/resources/{id}` | Get content, locale via header/query |
| GET | `/resources/{id}/locales` | List available locales |
| PUT | `/resources/{id}/translations/{locale}` | Upsert a translation |

## 4. Request / Response Examples

### Fallback chain
```
GET /resources/r1
Accept-Language: fr-CA,fr;q=0.9,en;q=0.5
```
If only `fr` and `en` (default) exist: response uses `fr`, includes
`resolved_locale: "fr"` and `requested_locale: "fr-CA"` so the client
knows a fallback occurred.

## 5. Constraints

- `Accept-Language` parsed with quality values, trying candidates in
  descending `q` order, each against exact match then base-language match.
- Query param `?locale=` bypasses header parsing entirely when present.
- Default locale (e.g. `en`) always guaranteed to exist for every resource — final fallback, never 404 purely due to locale.
- 404 only when the resource id itself doesn't exist, never for missing translations.

## 6. Suggested Database Schema

```sql
CREATE TABLE resource_translations (resource_id VARCHAR(100) NOT NULL, locale VARCHAR(10) NOT NULL, content TEXT NOT NULL, PRIMARY KEY (resource_id, locale));
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Request with a locale that has an exact match | Returns that locale, `resolved_locale` matches requested |
| 2 | Request with a regional variant, only base language exists | Falls back to base language |
| 3 | Request with a locale entirely unavailable | Falls back to default locale |
| 4 | Query param `?locale=` present | Overrides header entirely |
| 5 | Multiple `Accept-Language` values with q weights | Highest-q available match wins |
| 6 | Unknown resource id | 404 |
| 7 | Upsert a new translation | Immediately available on subsequent GETs |

## 8. Difficulty Level

🟢 Beginner — HTTP content negotiation parsing, no external infra needed.

## 9. Concepts Practiced

`rest-fundamentals`, `api-validation`, `crud`

## Stretch Goals (optional)

- Add pluralization rule support (different content per locale's plural category, not just flat string swap).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
