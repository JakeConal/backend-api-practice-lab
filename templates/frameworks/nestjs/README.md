# NestJS Implementation Scaffold

Standard Nest module-per-feature structure.

```
nestjs/
├── package.json
├── nest-cli.json
├── tsconfig.json
├── Dockerfile
├── docker-compose.yml            # if the problem needs DB/cache/queue
├── README.md                     # how to run, port, env vars
├── src/
│   ├── main.ts                   # bootstrap, global pipes/filters, Swagger setup
│   ├── app.module.ts
│   ├── common/
│   │   ├── filters/               # exception filters -> shared error envelope
│   │   ├── interceptors/          # logging, transform response
│   │   ├── pipes/                 # custom validation pipes if needed
│   │   └── decorators/            # e.g. @CurrentUser()
│   └── modules/
│       └── <resource>/
│           ├── <resource>.module.ts
│           ├── <resource>.controller.ts
│           ├── <resource>.service.ts
│           ├── dto/               # class-validator DTOs (Create/Update)
│           ├── entities/          # TypeORM/Prisma entities
│           └── <resource>.controller.spec.ts
└── test/
    └── <resource>.e2e-spec.ts     # Supertest e2e tests
```

## Conventions

- Controllers thin, delegate to services; services hold business logic and
  are the unit-test boundary.
- DTOs validated via `class-validator` + a global `ValidationPipe
  ({ whitelist: true, forbidNonWhitelisted: true })`.
- Global `HttpExceptionFilter` maps thrown exceptions to the shared error
  envelope.
- Persistence via TypeORM or Prisma (pick one per implementation, document
  in its README) — repositories injected via Nest's DI, not instantiated
  manually.
- `@nestjs/swagger` decorators kept in sync with the problem's canonical
  `openapi.yaml`.
- Tests: Jest for unit tests (`.spec.ts` next to source), Supertest for
  e2e (`test/*.e2e-spec.ts`).

## Defaults

- Node 20 LTS, Nest 10.x, npm or pnpm (document choice in the
  implementation's own README).

## Project Initialization

**Fastest path — copy the ready-made, verified scaffold:**
```bash
cp -r templates/frameworks/nestjs/scaffold/. problems/NNNN-slug/implementations/nestjs
cd problems/NNNN-slug/implementations/nestjs
npm install
cp .env.example .env
```
See `templates/frameworks/nestjs/scaffold/README.md` for what's included
and next steps. This scaffold is locally build/test/run verified (Nest 12,
Vitest + oxlint).

**From scratch instead:**

```bash
mkdir -p problems/NNNN-slug/implementations
cd problems/NNNN-slug/implementations

npx @nestjs/cli new nestjs --package-manager npm --skip-git
cd nestjs

# common extras as needed per problem:
npm install class-validator class-transformer
npm install @nestjs/config
npm install @nestjs/swagger swagger-ui-express
npm install @nestjs/typeorm typeorm pg          # database-integration problems
npm install @nestjs/jwt passport passport-jwt @nestjs/passport  # auth problems
npm install ioredis                              # caching/rate-limiting problems
npm install --save-dev @types/passport-jwt supertest
```

Scaffold a first resource module (repeat per resource once real work starts):
```bash
nest g module modules/<resource>
nest g controller modules/<resource>
nest g service modules/<resource>
```

### Pre-implementation checklist

1. `npm run start:dev` — confirm the default Nest hello-world route
   (`GET /`) responds before touching anything.
2. Add a `GET /health` controller and confirm it's reachable.
3. Wire the global `ValidationPipe` in `main.ts`
   (`app.useGlobalPipes(new ValidationPipe({ whitelist: true, forbidNonWhitelisted: true }))`)
   and a global exception filter mapping to the shared error envelope —
   set these up before writing feature DTOs so every new endpoint inherits
   them automatically.
4. Wire `@nestjs/swagger` (`SwaggerModule.setup('docs', app, document)`)
   and confirm `/docs` loads.
5. If the problem needs a DB/cache, copy a `docker-compose.yml` here,
   `docker compose up -d`, configure `@nestjs/config` + `.env` (commit
   `.env.example` only), and confirm the app connects on `start:dev`.
6. `npm run test` and `npm run test:e2e` — confirm the generated
   placeholder tests pass before writing real ones.
7. Only then build out modules/controllers/services against the problem's
   `openapi.yaml`.
