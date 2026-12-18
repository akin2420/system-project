# Installation Guide

This guide explains how to install and run the Student Information System (SIS) on Ubuntu.

## 1. Requirements

| Tool | Purpose |
|---|---|
| Ubuntu 22.04 or newer | Host operating system |
| Docker | Runs the PostgreSQL and application containers |
| Git | Clones the repository |
| ShellCheck (optional) | Checks the Bash scripts |

Docker Compose is **not** needed. All containers are managed by Bash scripts.

## 2. Install Docker and Git

```bash
sudo apt update
sudo apt install -y docker.io git shellcheck
sudo systemctl enable --now docker
sudo usermod -aG docker $USER
```

Log out and log in again (or reboot) so that you can run `docker` without `sudo`.

Check:

```bash
docker run --rm hello-world
```

## 3. Get the project

```bash
git clone https://github.com/akin2420/system-project.git
cd system-project
```

## 4. Configure

```bash
cp .env.example .env
nano .env          # change POSTGRES_PASSWORD
```

| Variable | Default | Description |
|---|---|---|
| `POSTGRES_USER` | `sis_user` | Database user |
| `POSTGRES_PASSWORD` | `change_me` | Database password (change it) |
| `POSTGRES_DB` | `sis_db` | Database name |
| `POSTGRES_IMAGE` | `postgres:latest` | Official PostgreSQL image |
| `DB_WAIT_RETRIES` | `30` | Seconds to wait for the database |
| `NETWORK_NAME` | `sis-net` | Private Docker network |
| `VOLUME_NAME` | `sis-pgdata` | Volume for database data |
| `APP_IMAGE` | `akin2420a/sis-project-app` | Application image |

`.env` is ignored by Git and must never be committed.

## 5. Start

```bash
./scripts/start.sh
```

This creates the network and volume, starts PostgreSQL, waits until it is ready,
builds the application image and runs the app once (`list`).

Running it again is safe: existing resources are reused.

## 6. Verify

```bash
./scripts/status.sh      # everything should be running / exists / built
./scripts/test.sh        # 19 tests should pass
./sis list
```

## 7. Stop and reset

```bash
./scripts/stop.sh        # stop containers and network, keep data
./scripts/reset.sh       # remove everything, including all data
```

## Alternative: use the image from Docker Hub

```bash
docker pull akin2420a/sis-project-app:latest
```

## Troubleshooting

| Problem | Solution |
|---|---|
| `permission denied ... docker.sock` | Add your user to the `docker` group and log in again |
| `.env not found` | Run `cp .env.example .env` |
| `database was not ready after 30 seconds` | Check `docker logs sis-db`, increase `DB_WAIT_RETRIES` |
| `database container 'sis-db' is not running` | Run `./scripts/start.sh` first |
