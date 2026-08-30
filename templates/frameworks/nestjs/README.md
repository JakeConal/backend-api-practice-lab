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
