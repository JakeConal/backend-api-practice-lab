# 0016 - Full-Text Product Search

> Difficulty: 🟡 Intermediate

## 1. Problem Description

Extend a product catalog (conceptually similar to problem 0003, but this
problem is entirely about search) with real full-text search: relevance
ranking, typo tolerance/prefix matching, and highlighted snippets —
instead of a `LIKE '%term%'` substring filter. This is about using your
framework/database's actual search capabilities (Postgres
`tsvector`/`pg_trgm`, or an embedded search engine) rather than
pagination/filtering mechanics.

## 2. Functional Requirements

- [ ] Seed a product catalog (name, description, category) — at least 100
      products for the ranking to be meaningfully observable
- [ ] `GET /search?q=...` returns results ranked by relevance, not
      insertion order
- [ ] Support multi-word queries (`"wireless mouse"` should rank products
      containing both words higher than only one)
- [ ] Prefix/typo tolerance: a query like `"wirless"` or `"wirel"` should
      still surface "Wireless Mouse" (via trigram similarity, prefix
      matching, or an embedded search engine — your choice, document it)
- [ ] Return a highlighted snippet showing where the match occurred in
      each result
- [ ] Combine search with a category filter (search within a category)
- [ ] Paginate search results

## 3. API Endpoints

| Method | Path | Description | Auth required |
|---|---|---|---|
| GET | `/search` | Full-text search with ranking + snippets | No |
| GET | `/products/{id}` | Get one product (for reference/detail view) | No |

## 4. Request / Response Examples

### Search

```http
GET /search?q=wireless+mouse&category=electronics&page=1&page_size=10
```

`200 OK`:
```json
{
  "items": [
    {
      "id": "p1",
      "name": "Wireless Mouse",
      "category": "electronics",
      "score": 0.87,
      "snippet": "<mark>Wireless</mark> optical <mark>mouse</mark> with USB receiver"
    }
  ],
  "page": 1,
  "page_size": 10,
  "total": 1,
  "query": "wireless mouse"
}
```

### Typo-tolerant search

```http
GET /search?q=wirless
```

`200 OK`: still returns "Wireless Mouse" among results (lower `score` than
an exact match would get), demonstrating fuzzy matching works.

### Empty query

`400 Bad Request`:
```json
{
  "error": {
    "code": "VALIDATION_ERROR",
    "message": "q is required and must be non-empty",
    "details": {}
  }
}
```

## 5. Constraints

- `q`: required, 1-200 characters.
- Results must be ordered by relevance score descending — verify with a
  test that an exact-match product outranks a partial/fuzzy match for the
  same query.
- Document which search technique you used and why in your
  implementation's own README (Postgres `tsvector` + `ts_rank`, Postgres
  `pg_trgm` similarity, SQLite FTS5, or an embedded engine like
  Meilisearch/Typesense/Elasticsearch if you want the stretch).
- `category` filter is optional and, when present, is a strict `AND` with
  the search — not itself part of the ranking.

## 6. Suggested Database Schema

```sql
CREATE TABLE products (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    name VARCHAR(255) NOT NULL,
    description TEXT,
    category VARCHAR(100) NOT NULL,
    search_vector TSVECTOR GENERATED ALWAYS AS (
        setweight(to_tsvector('english', coalesce(name, '')), 'A') ||
        setweight(to_tsvector('english', coalesce(description, '')), 'B')
    ) STORED
);

CREATE INDEX idx_products_search ON products USING GIN(search_vector);
-- For typo tolerance, also consider pg_trgm:
-- CREATE EXTENSION pg_trgm;
-- CREATE INDEX idx_products_name_trgm ON products USING GIN (name gin_trgm_ops);
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Search for an exact product name | That product ranks first with a high score |
| 2 | Multi-word query matching both words in one product | That product outranks a product matching only one word |
| 3 | Typo query (`"wirless"`) | Still returns the intended product among results |
| 4 | Query with no matches | 200, `items: []`, `total: 0` (not a 404) |
| 5 | Empty `q` | 400 |
| 6 | Search combined with `category` filter | Only results from that category returned, still ranked |
| 7 | Snippet contains highlight markers around the matched term | Verified in response body |
| 8 | Pagination of search results | Page 2 returns the correct next slice, still ordered by score |

## 8. Difficulty Level

🟡 Intermediate — requires using a real search index/technique rather than
a `LIKE` filter, and verifying ranking behavior, but doesn't require
external infra beyond the database (unless you choose the stretch goal).

## 9. Concepts Practiced

`full-text-search`, `filtering-sorting`, `pagination`, `api-validation`,
`database-integration`

## Stretch Goals (optional)

- Swap Postgres FTS for a dedicated search engine (Meilisearch/Typesense)
  and compare setup complexity + relevance quality.
- Add `caching` for common queries.
- Add search analytics: track top queries and zero-result queries
  (`observability`).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
