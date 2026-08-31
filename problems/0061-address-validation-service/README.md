# 0061 - Address Validation Service

> Difficulty: 🟢 Beginner

## 1. Problem Description

Validate and normalize postal addresses against a set of structural
rules (required fields per country, format normalization), with a
lightweight standardization pass (uppercasing state codes, trimming,
zip format checks) — a common building block before order/shipping flows.

## 2. Functional Requirements

- [ ] Validate an address against country-specific rules (support at
      least 2 countries with different required-field sets, e.g. US and UK)
- [ ] Normalize an address: trim whitespace, standardize casing, format
      postal code per country pattern
- [ ] Return field-level validation errors (which field, what's wrong)
- [ ] Batch validate multiple addresses in one call

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/addresses/validate` | Validate + normalize one address |
| POST | `/addresses/validate-batch` | Validate + normalize many |

## 4. Request / Response Examples

### Invalid
```json
{ "country": "US", "line1": "123 Main St", "city": "Springfield", "zip": "abc" }
```
```json
{ "valid": false, "errors": [{ "field": "zip", "message": "US zip codes must be 5 digits or ZIP+4" }, { "field": "state", "message": "state is required for US addresses" }] }
```

### Valid + normalized
```json
{ "valid": true, "normalized": { "country": "US", "line1": "123 Main St", "city": "Springfield", "state": "IL", "zip": "62704" } }
```

## 5. Constraints

- Per-country required fields: document exact rule set for each supported country (e.g. US requires state+zip, UK requires postcode, no state).
- Normalization: trim all string fields, uppercase 2-letter state/country codes, zip format per country regex.
- Batch validate: partial success allowed — each address validated independently, one bad address doesn't fail the whole batch.

## 6. Suggested Database Schema

Not required — stateless validation service, no persistence needed.

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Valid US address | `valid: true`, normalized fields |
| 2 | US address missing state | `valid: false`, field-level error |
| 3 | Invalid US zip format | `valid: false`, field-level error |
| 4 | Valid UK address (no state field required) | `valid: true` |
| 5 | Unsupported country code | 400 |
| 6 | Batch with a mix of valid/invalid | Each address independently reported |
| 7 | Address with extra whitespace | Normalized output is trimmed |

## 8. Difficulty Level

🟢 Beginner — pure validation/transformation logic, no persistence or concurrency concerns.

## 9. Concepts Practiced

`api-validation`, `error-handling`, `input-sanitization`

## Stretch Goals (optional)

- Integrate with a real geocoding API to confirm the address actually exists (network call + error handling for that dependency).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
