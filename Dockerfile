# Dockerfile for the SIS C++ application (multi-stage build).
#
# Stage 1 "build": compiler, libpqxx headers and GoogleTest.
#                  Builds the app and the tests. Also used by scripts/test.sh.
# Stage 2 "runtime": only the libpqxx runtime library and the binary.
#                    Much smaller image, runs as a non-root user.

FROM ubuntu:24.04 AS build

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
        pkg-config \
        libpqxx-dev \
        libgtest-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/
COPY tests/ tests/

RUN cmake -S . -B build && cmake --build build -j"$(nproc)"


FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
        libpqxx-7.8t64 \
    && rm -rf /var/lib/apt/lists/*

COPY --from=build /src/build/sis /usr/local/bin/sis

WORKDIR /app
USER ubuntu

ENTRYPOINT ["sis"]
CMD ["--help"]
