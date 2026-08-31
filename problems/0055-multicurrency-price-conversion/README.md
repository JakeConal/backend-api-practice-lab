# 0055 - Multi-Currency Price Conversion

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Store product prices in a base currency and expose them converted to any
supported currency using periodically refreshed FX rates, with a
consistent, documented rounding strategy and correct handling of stale
rate data.

## 2. Functional Requirements

- [ ] Store FX rates (base currency → target currency, refreshed on an
      interval from a background job hitting a rate source — mock for
      this problem)
- [ ] Get a product's price converted to a requested currency
- [ ] Get a full price list converted to a requested currency in one call
      (bulk conversion, not N calls)
- [ ] Reject requests for unsupported currencies
- [ ] Flag responses using a stale rate (older than a threshold, e.g. 24h) via a response field, not silently

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| GET | `/products/{id}/price?currency=EUR` | Converted price for one product |
| GET | `/products/prices?currency=EUR` | Converted prices for all products |
| GET | `/fx-rates` | Current known rates + freshness |

## 4. Request / Response Examples

### Converted price
```json
{ "product_id": "p1", "amount": 91.23, "currency": "EUR", "rate_used": 0.9123, "rate_as_of": "2026-08-30T11:00:00Z", "stale": false }
```

### Unsupported currency
`400 Bad Request`: `{ "error": { "code": "UNSUPPORTED_CURRENCY", "message": "XYZ is not a supported currency", "details": {} } }`

## 5. Constraints

- Rounding: round to 2 decimal places using standard currency rounding
  (half-up), applied AFTER conversion, not on intermediate values.
- Staleness threshold: 24h since `rate_as_of`; stale responses still
  return data (never block on stale rates) but set `stale: true`.
- Base currency is fixed (e.g. USD); all products stored in base currency.

## 6. Suggested Database Schema

```sql
CREATE TABLE products (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), name VARCHAR(255) NOT NULL, base_price NUMERIC(12,2) NOT NULL);
CREATE TABLE fx_rates (currency VARCHAR(3) PRIMARY KEY, rate NUMERIC(12,6) NOT NULL, updated_at TIMESTAMPTZ NOT NULL);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Get price in the base currency | Amount unchanged, rate 1.0 |
| 2 | Get price in a supported non-base currency | Correctly converted and rounded |
| 3 | Get price in an unsupported currency | 400 |
| 4 | Bulk price list conversion | All products converted with the same rate snapshot |
| 5 | Rate older than 24h | `stale: true`, data still returned |
| 6 | Rate refresh background job runs | `rate_as_of` updates, `stale` flips back to false |

## 8. Difficulty Level

🟡 Intermediate — deterministic numeric rounding plus explicit staleness handling instead of silent failure.

## 9. Concepts Practiced

`background-jobs`, `api-validation`, `error-handling`, `database-integration`

## Stretch Goals (optional)

- Support locking a price at checkout time so conversion doesn't drift mid-transaction.

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
