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
