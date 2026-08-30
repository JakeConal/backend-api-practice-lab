# Contributing

Contributions are welcome — new problems, new framework implementations, or
fixes to existing ones.

## Adding a new problem

Use the scaffolder and follow the existing problems (0001-0005) as your
format reference:

```bash
./scripts/new_problem.sh <NNNN> <kebab-case-slug>
```

Then fully write `README.md` (all required sections — see
`templates/problem-README-template.md`) and `openapi.yaml`, add a row to
`docs/progress-tracker.md`, and open a PR. If you have an AI coding agent
that supports `AGENTS.md`, it can do this for you — see the root
`README.md`'s "Using an AI agent to add new problems" section.

Please:
- Pick a difficulty per `docs/difficulty-levels.md`'s rubric.
- Use concept tags only from `docs/concepts-glossary.md` (add new ones
  there first if genuinely needed).
- Validate the OpenAPI spec: `npx @redocly/cli lint problems/<slug>/openapi.yaml`.
- Don't force every problem into every framework.

## Adding a framework implementation

Follow the matching guide in `templates/frameworks/<name>/README.md`
(Project Initialization + Pre-implementation checklist) before writing
business logic. Implementations must:
- Live fully inside `problems/<slug>/implementations/<framework>/`,
  independent of every other implementation.
- Conform to the problem's `openapi.yaml` contract.
- Ship tests (unit and/or integration) idiomatic to the framework.
- Include a Dockerfile (and `docker-compose.yml` if the problem needs a
  DB/cache/queue) and a short README with run instructions.

## Adding a new framework entirely

1. Create `templates/frameworks/<name>/scaffold/` and
   `templates/frameworks/<name>/README.md` following the existing five as
   a template (structure, conventions, project initialization,
   pre-implementation checklist).
2. Open a PR — no need to backfill every existing problem in the new
   framework; add implementations incrementally.

## Pull requests

- Keep PRs scoped: one new problem, or one new implementation, or one fix
  — not a mix.
- Commit messages: plain description of the change, no task/ticket/index
  numbers beyond a problem's own `NNNN` identifier.
- Run the OpenAPI lint and any implementation's test suite before opening
  the PR.
