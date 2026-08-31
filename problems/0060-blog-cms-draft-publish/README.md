# 0060 - Blog CMS with Draft/Publish Workflow

> Difficulty: 🟢 Beginner

## 1. Problem Description

A blogging CMS backend: posts have draft and published states, versioned
content (each save creates a new version, published pointer references a
specific version), and scheduled publishing (publish at a future
timestamp automatically).

## 2. Functional Requirements

- [ ] Create a draft post (title, body, slug)
- [ ] Edit a draft (creates a new version, does not overwrite history)
- [ ] Publish a post: either immediately or scheduled for a future time
- [ ] Get the published version of a post by slug (public endpoint —
      only ever shows the published version, never drafts)
- [ ] Get a post's full version history (author-only)
- [ ] Unpublish a post (returns to draft, public endpoint 404s again)
- [ ] Background job publishes scheduled posts when their time arrives

## 3. API Endpoints

| Method | Path | Description |
|---|---|---|
| POST | `/posts` | Create draft |
| PATCH | `/posts/{id}` | Edit (new version) |
| POST | `/posts/{id}/publish` | Publish now or schedule |
| POST | `/posts/{id}/unpublish` | Revert to draft |
| GET | `/posts/{id}/versions` | Version history |
| GET | `/public/posts/{slug}` | Public published view |

## 4. Request / Response Examples

### Scheduled publish
```json
{ "publish_at": "2026-09-01T09:00:00Z" }
```
### Public view of an unpublished slug
`404 Not Found` — indistinguishable from a nonexistent slug (don't leak draft existence).

## 5. Constraints

- Editing a published post creates a new draft version; the publicly
  visible version doesn't change until that new version is explicitly published.
- `publish_at` in the past: publishes immediately.
- Slug must be unique among currently published posts (draft-only slugs may collide until published).

## 6. Suggested Database Schema

```sql
CREATE TABLE posts (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), slug VARCHAR(255) NOT NULL, published_version_id UUID, status VARCHAR(20) NOT NULL DEFAULT 'draft', scheduled_publish_at TIMESTAMPTZ);
CREATE TABLE post_versions (id UUID PRIMARY KEY DEFAULT gen_random_uuid(), post_id UUID NOT NULL REFERENCES posts(id), title VARCHAR(255) NOT NULL, body TEXT NOT NULL, created_at TIMESTAMPTZ NOT NULL DEFAULT now());
```

## 7. Test Cases

| # | Scenario | Expected Result |
|---|---|---|
| 1 | Create a draft | 201, not visible on public endpoint |
| 2 | Publish immediately | Public endpoint now returns it |
| 3 | Edit a published post | New version created, public view unchanged until re-published |
| 4 | Publish the new version | Public view updates to new content |
| 5 | Schedule a future publish | Not visible publicly until the scheduled time (simulate time passing) |
| 6 | Unpublish | Public endpoint 404s again |
| 7 | Version history | Shows all saved versions in order |

## 8. Difficulty Level

🟢 Beginner — versioned content plus a simple scheduled-publish background job.

## 9. Concepts Practiced

`crud`, `background-jobs`, `error-handling`, `database-integration`

## Stretch Goals (optional)

- Add rollback (republish a previous version as the current published one).

## Implementations

| Framework | Status | Notes |
|---|---|---|
| Spring Boot | ⬜ not started | |
| Go | ⬜ not started | |
| FastAPI | ⬜ not started | |
| NestJS | ⬜ not started | |
| C++ | ⬜ not started | |
