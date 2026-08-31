# syntax=docker/dockerfile:1
FROM mcr.microsoft.com/vscode/devcontainers/cpp:ubuntu-22.04 AS build
WORKDIR /src

RUN apt-get update && apt-get install -y --no-install-recommends \
    curl zip unzip tar git ninja-build \
    && rm -rf /var/lib/apt/lists/*

RUN git clone --depth 1 https://github.com/microsoft/vcpkg /opt/vcpkg \
    && /opt/vcpkg/bootstrap-vcpkg.sh

COPY . .
RUN cmake -B build -S . -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE=/opt/vcpkg/scripts/buildsystems/vcpkg.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --target app

FROM ubuntu:22.04
WORKDIR /app
COPY --from=build /src/build/app ./app
EXPOSE 8080
ENTRYPOINT ["./app"]
