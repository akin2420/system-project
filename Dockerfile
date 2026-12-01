# Dockerfile for the SIS C++ application.
# Week 1: builds the project with CMake inside the container.
# Week 2: will be improved (multi-stage build, libpqxx).

FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
        libpqxx-dev \
        libpq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/

RUN cmake -S . -B build && cmake --build build

ENTRYPOINT ["/app/build/sis"]
CMD ["--help"]
