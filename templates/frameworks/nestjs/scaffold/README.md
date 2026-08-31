# NestJS API Scaffold

Working starter: `examples` feature module (Controller → Service →
DTO/Entity), global `ValidationPipe`, a global exception filter producing
the shared error envelope, health controller, and a full unit + e2e test
suite — copy this whole folder as the starting point for a new
`implementations/nestjs/`.

Generated with the current Nest CLI (v12, Vitest + oxlint instead of
Jest/ESLint) and locally verified: `npm run build`, `npm test` (3/3 unit
tests passing), `npm run test:e2e` (5/5 e2e tests passing), and
`npm run start` with live `curl` checks against `/health` and `/examples`.

## Setup

```bash
cp -r templates/frameworks/nestjs/scaffold/. problems/NNNN-slug/implementations/nestjs
cd problems/NNNN-slug/implementations/nestjs
npm install
cp .env.example .env
```

## Run

```bash
npm run start:dev
curl localhost:3000/health
curl -X POST localhost:3000/examples -H "Content-Type: application/json" -d '{"name":"hello"}'
```

## Test

```bash
npm test          # unit tests (vitest)
npm run test:e2e  # end-to-end tests (vitest + supertest)
```

## What's included

- `src/modules/examples/` — `examples.controller.ts`, `examples.service.ts`,
  `examples.module.ts`, `dto/create-example.dto.ts` (class-validator),
  `entities/example.entity.ts`, plus `examples.service.spec.ts` unit tests
- `src/common/filters/all-exceptions.filter.ts` — global filter mapping
  every thrown exception to the shared error envelope
- `src/common/exceptions/not-found-app.exception.ts` — example domain exception
- `src/health.controller.ts` — health check
- `src/main.ts` — global `ValidationPipe` + exception filter wiring
- `test/examples.e2e-spec.ts` — Supertest e2e tests covering CRUD, validation, 404
- `Dockerfile` — multi-stage build
- `.env.example`

## Next steps for a real problem

1. Rename `Example*`/`examples` to the problem's real domain.
2. Swap the in-memory `Map` in `ExamplesService` for TypeORM or Prisma —
   add `@nestjs/typeorm typeorm pg` (or Prisma equivalent), inject a real
   repository via Nest's DI.
3. Add `@nestjs/swagger` if you want live Swagger UI matching the
   problem's `openapi.yaml`.
4. Add a `docker-compose.yml` here if the problem needs a DB/cache/queue.
5. Build out modules/controllers to match the problem's `openapi.yaml`.

See `templates/frameworks/nestjs/README.md` for full conventions and the
pre-implementation checklist.
