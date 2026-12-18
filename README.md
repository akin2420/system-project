# Student Information System (SIS) with Docker Containers

![CI](https://github.com/akin2420/system-project/actions/workflows/ci.yml/badge.svg)

A C++ command-line Student Information System that stores student records in
PostgreSQL. It runs in two Docker containers and is orchestrated with Bash
scripts only (no Docker Compose).

## Docker Hub

Application image (public): **https://hub.docker.com/r/akin2420a/sis-project-app**

```bash
docker pull akin2420a/sis-project-app:latest
```

## Features

- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL access with **libpqxx**
- **Transactions**: commit on success, rollback on any error
- Input validation, error handling with exit codes, logging to `logs/sis.log`
- 19 tests (12 unit + 7 integration) with GoogleTest
- GitHub Actions CI: shellcheck, build + tests, Docker build
- Multi-stage Dockerfile (image 733MB -> 146MB), non-root user

## Architecture

```
         private bridge network: sis-net
 +----------------------+        +----------------------+
 |  sis-app (C++ CLI)   | -----> |  sis-db (postgres)   |
 |  multi-stage image   |  5432  |  volume: sis-pgdata  |
 +----------------------+        +----------------------+
```

## Quick start

```bash
cp .env.example .env
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
```

## Scripts

| Script | Description |
|---|---|
| `scripts/start.sh` | Network, volume, PostgreSQL, `pg_isready` wait, build and run (idempotent) |
| `scripts/stop.sh` | Stops and removes containers and network, keeps the volume |
| `scripts/reset.sh` | Removes containers, network and volume |
| `scripts/status.sh` | Shows containers, network, volume, database and image status |
| `scripts/push.sh` | Pushes the image to Docker Hub (`./scripts/push.sh v1.0`) |
| `scripts/test.sh` | Runs all tests in a container on the SIS network |
| `sis` | Runs one CLI command in the app container |

All scripts use `set -euo pipefail`, `trap`, read settings from `.env` and pass `shellcheck`.

## Project structure

```
.
├── include/              C++ headers
├── src/                  C++ sources (cli, validator, logger, repository...)
├── tests/                unit and integration tests
├── scripts/              Bash orchestration scripts
├── .github/workflows/    CI pipeline
├── Dockerfile            multi-stage build
├── CMakeLists.txt
├── sis                   CLI wrapper
└── .env.example
```

## Documentation
