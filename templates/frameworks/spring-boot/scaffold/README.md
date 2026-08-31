# Spring Boot API Scaffold

Working starter: full layered architecture (Controller → Service →
Repository → Entity), DTOs, global exception handler producing the shared
error envelope, H2 in-memory DB via Spring Data JPA, springdoc-openapi
Swagger UI, Actuator health, and a MockMvc integration test suite — copy
this whole folder as the starting point for a new `implementations/spring-boot/`.

Built with Spring Boot 3.5.6 / Java 21 / Maven, and locally verified:
`mvn clean compile`, `mvn test` (6/6 passing), and `mvn spring-boot:run`
with live `curl` checks against `/health`, `/examples`, and `/swagger-ui.html`.

## Setup

```bash
cp -r templates/frameworks/spring-boot/scaffold/. problems/NNNN-slug/implementations/spring-boot
cd problems/NNNN-slug/implementations/spring-boot
# rename the com.practice.scaffold package to match your problem if desired
chmod +x mvnw
sed -i 's/\r$//' mvnw   # only needed if git checked it out with CRLF on Windows
```

## Run

```bash
./mvnw spring-boot:run
curl localhost:8080/health
curl -X POST localhost:8080/examples -H "Content-Type: application/json" -d '{"name":"hello"}'
# Swagger UI: http://localhost:8080/swagger-ui.html
```

## Test

```bash
./mvnw test
```

## What's included

- `entity/ExampleEntity.java` — JPA entity
- `dto/ExampleCreateRequest.java`, `dto/ExampleResponse.java` — request/response DTOs (never expose entities directly)
- `repository/ExampleRepository.java` — Spring Data JPA repository
- `service/ExampleService.java` — business logic
- `controller/ExampleController.java`, `controller/HealthController.java` — thin REST controllers
- `exception/GlobalExceptionHandler.java`, `exception/ErrorResponse.java` — `@RestControllerAdvice` mapping to the shared error envelope
- `src/test/.../controller/ExampleControllerTest.java` — MockMvc integration tests (CRUD, validation, 404)
- H2 in-memory DB configured in `application.properties` — swap for Postgres when a problem needs real persistence
- `Dockerfile` — multi-stage build
- `.env.example` — Postgres connection vars, for when you outgrow H2

## Next steps for a real problem

1. Rename `Example*` classes to the problem's real domain.
2. Swap H2 for Postgres: add `postgresql` runtime dependency (already
   resolvable from Spring Initializr), update `application.properties`
   with the vars from `.env.example`.
3. Add a `docker-compose.yml` here if the problem needs a DB/cache/queue.
4. Build out controllers/services/repositories to match the problem's
   `openapi.yaml`, and cross-check against the generated
   `/v3/api-docs` / `/swagger-ui.html`.

See `templates/frameworks/spring-boot/README.md` for full conventions and
the pre-implementation checklist.
