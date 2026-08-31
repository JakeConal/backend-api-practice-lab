# 0066 - Domain Availability Checker

> Difficulty: 🟢 Beginner

## 1. Problem Description

Check domain name availability across TLDs, with results cached briefly
to avoid hammering an upstream WHOIS/registrar API (simulate the
upstream for this problem), and a bulk-check endpoint for multiple names
at once.

## 2. Functional Requirements

- [ ] Check availability for one domain name across a set of TLDs
- [ ] Bulk check multiple base names, each across the same TLD set, in one call
- [ ] Cache results for a short TTL (e.g. 60s) to avoid redundant upstream lookups
- [ ] Suggest alternative names if all checked TLDs for a name are taken (simple heuristic: prefix/suffix variations)
- [ ] Validate domain name format (length, allowed characters) before checking

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/domains/check?name=&tlds=com,net,io` | Check one name across TLDs |
| POST | `/domains/check-bulk` | Check many names |

## 4. Request / Response Examples

### Check
```json
{ "name": "myapp", "results": [{ "tld": "com", "available": false }, { "tld": "io", "available": true }], "cached": true, "suggestions": ["myapp-app", "getmyapp"] }
```

### Invalid format
`400 Bad Request`: `{ "error": { "code": "INVALID_DOMAIN_FORMAT", "message": "Domain names must be 1-63 chars, alphanumeric and hyphens only", "details": {} } }`

## 5. Constraints

- Cache TTL: 60s per (name, tld) pair; `cached: true` in response when served from cache.
- Domain format: 1-63 chars, `[a-z0-9-]`, no leading/trailing hyphen.
- Suggestions only included when ALL requested TLDs for a name are unavailable.

## 6. Suggested Database Schema

Not required — an in-memory TTL cache is sufficient; no persistence needed.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Check a name with a mix of available/taken TLDs | Correct per-TLD results |
| 2 | Repeat the same check within TTL | `cached: true`, no new upstream call (verify via call counter in tests) |
| 3 | Repeat after TTL expires | `cached: false`, fresh lookup |
| 4 | Invalid domain format | 400 |
| 5 | All requested TLDs taken | Suggestions included |
| 6 | Bulk check with several names | Each name's results independently correct |

## 8. Difficulty Level

🟢 Beginner — caching mechanics with a simple TTL, minimal domain logic.

## 9. Concepts Practiced

`caching`, `api-validation`, `rest-fundamentals`

## Stretch Goals (optional)

- Add rate limiting on the upstream simulation to demonstrate cache hit-rate under load.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
