# Spring Boot Implementation Scaffold

Expected structure for every `implementations/spring-boot/` (production-style,
layered architecture):

```
spring-boot/
├── pom.xml (or build.gradle.kts)
├── Dockerfile
├── docker-compose.yml            # if the problem needs DB/cache/queue
├── README.md                     # how to run, port, env vars
└── src/
    ├── main/
    │   ├── java/.../
    │   │   ├── controller/        # @RestController - HTTP layer only
    │   │   ├── service/           # business logic, @Service
    │   │   ├── repository/        # Spring Data JPA repositories
    │   │   ├── dto/                # request/response DTOs (never expose entities directly)
    │   │   ├── entity/            # @Entity JPA models
    │   │   ├── exception/         # custom exceptions + @ControllerAdvice handler
    │   │   ├── config/            # security, OpenAPI, CORS, beans
    │   │   └── Application.java
    │   └── resources/
    │       ├── application.yml
    │       └── db/migration/      # Flyway/Liquibase migrations if used
    └── test/
        └── java/.../
            ├── controller/         # @WebMvcTest / MockMvc slice tests
            ├── service/            # unit tests w/ Mockito
            └── integration/        # @SpringBootTest w/ Testcontainers
```

## Conventions

- Controllers depend only on services, never repositories directly.
- DTOs are mapped with MapStruct or manual mappers — entities never cross
  the controller boundary.
- Global error handling via `@RestControllerAdvice` mapping domain
  exceptions to the shared error envelope (see `docs/api-spec-guidelines.md`).
- Validation via `jakarta.validation` annotations on DTOs + `@Valid`.
- Use `springdoc-openapi-starter-webmvc-ui` to expose `/swagger-ui.html`;
  cross-check the generated spec against the problem's `openapi.yaml`.
- Tests: JUnit 5 + Mockito for units, Testcontainers for integration tests
  against a real Postgres/Redis/etc.

## Defaults

- Java 21, Spring Boot 3.3.x, Maven wrapper (`./mvnw`) committed.

## Project Initialization

**Fastest path — copy the ready-made, verified scaffold:**
```bash
cp -r templates/frameworks/spring-boot/scaffold/. problems/NNNN-slug/implementations/spring-boot
cd problems/NNNN-slug/implementations/spring-boot
chmod +x mvnw
```
See `templates/frameworks/spring-boot/scaffold/README.md` for what's
included and next steps. This scaffold is locally build/test/run verified
(Spring Boot 3.5.6 / Java 21).

**From scratch instead:**

Run from inside the problem's `implementations/spring-boot/` folder (create
it first: `mkdir -p problems/NNNN-slug/implementations/spring-boot`).

**Option A — Spring Initializr CLI (`curl`, no local install needed):**
```bash
cd problems/NNNN-slug/implementations/spring-boot
curl https://start.spring.io/starter.zip \
  -d type=maven-project \
  -d language=java \
  -d bootVersion=3.3.4 \
  -d javaVersion=21 \
  -d groupId=com.practice \
  -d artifactId=NNNN-slug \
  -d name=NNNN-slug \
  -d packageName=com.practice.NNNNslug \
  -d dependencies=web,validation,data-jpa,postgresql,lombok,testcontainers,springdoc-openapi-starter-webmvc-ui \
  -o project.zip
unzip project.zip && rm project.zip
```
Adjust `dependencies=` per problem (e.g. add `security`, `oauth2-resource-server`
for auth problems; drop `data-jpa,postgresql` if in-memory only).

**Option B — Spring Boot CLI / IDE:** use IntelliJ's "New Project → Spring
Initializr" wizard with the same settings, or `spring init` if the Spring
Boot CLI is installed.

### Pre-implementation checklist

1. `chmod +x mvnw` (and strip CRLF if the zip was extracted on Windows:
   `sed -i 's/\r$//' mvnw`).
2. `./mvnw clean verify` — confirm the generated skeleton builds and the
   placeholder test passes before writing any real code.
3. Add a trivial `GET /health` (or rely on Actuator's `/actuator/health`
   via the `spring-boot-starter-actuator` dependency) — verify the app
   boots and responds before implementing business logic.
4. Copy `docker-compose.yml` here if the problem needs Postgres/Redis/etc.,
   point `application.yml`'s datasource at it, confirm `./mvnw spring-boot:run`
   connects successfully.
5. Wire `springdoc-openapi` and confirm `/swagger-ui.html` comes up.
6. Only then start implementing controllers/services/repositories against
   the problem's `openapi.yaml`.
