# Student Information System (SIS) with Docker Containers

A C++ command-line Student Information System that stores student records
in PostgreSQL. It runs in two Docker containers (PostgreSQL + C++ app)
orchestrated with Bash scripts (no Docker Compose).

> Status: Week 2 - Docker containers and Bash orchestration

## Docker Hub

Application image: https://hub.docker.com/r/akin2420a/sis-project-app

```bash
docker pull akin2420a/sis-project-app:latest
```

## Architecture

```
         private bridge network: sis-net
 +----------------------+        +----------------------+
 |  sis-app (C++ CLI)   | -----> |  sis-db (postgres)   |
 |  custom Dockerfile   |  5432  |  volume: sis-pgdata  |
 +----------------------+        +----------------------+
```

## Quick start

```bash
cp .env.example .env        # then edit the values
./scripts/start.sh          # network, volume, database, build, run
./scripts/status.sh         # show status
./scripts/stop.sh           # stop containers, keep data
```

## Scripts

| Script | Description |
|---|---|
| `scripts/start.sh` | Creates network and volume, starts PostgreSQL, waits with `pg_isready`, builds and runs the app (idempotent) |
| `scripts/stop.sh` | Stops and removes containers and network, keeps the volume |
| `scripts/status.sh` | Shows containers, network, volume, database and image status |
| `scripts/push.sh` | Pushes the image to Docker Hub: `./scripts/push.sh v0.2` |

## Branch strategy

- `main`: stable releases
- `develop`: integration branch
- `feature/*`: one branch per issue, merged into `develop` via Pull Request
