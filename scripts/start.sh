#!/usr/bin/env bash
# start.sh - Starts the Student Information System (SIS) environment.
#
# Steps (idempotent - safe to run multiple times):
#   1. Load environment variables from .env
#   2. Create the private Docker network (if missing)
#   3. Create the named volume for PostgreSQL data (if missing)
#   4. Start the PostgreSQL container (if not running)
#   5. Wait until the database is ready (pg_isready)
#   6. Build the C++ application image
#   7. Run the application container on the same network
#
# NOTE: Week 1 skeleton. Steps 2-7 are implemented in Week 2.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
    echo "[start.sh] $(date '+%Y-%m-%d %H:%M:%S') $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "ERROR: start.sh failed with exit code ${exit_code}"
    fi
}
trap cleanup EXIT

load_env() {
    if [[ ! -f "$ENV_FILE" ]]; then
        log "ERROR: ${ENV_FILE} not found. Copy .env.example to .env first."
        exit 1
    fi
    set -a
    # shellcheck source=/dev/null
    source "$ENV_FILE"
    set +a
    log "Environment loaded from .env"
}

create_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        log "Network '${NETWORK_NAME}' already exists, skipping"
    else
        docker network create --driver bridge "$NETWORK_NAME" >/dev/null
        log "Network '${NETWORK_NAME}' created"
    fi
}

create_volume() {
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        log "Volume '${VOLUME_NAME}' already exists, skipping"
    else
        docker volume create "$VOLUME_NAME" >/dev/null
        log "Volume '${VOLUME_NAME}' created"
    fi
}
start_database() {
    local state
    state="$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER" 2>/dev/null || echo "missing")"

    if [[ "$state" == "true" ]]; then
        log "Database container '${DB_CONTAINER}' is already running, skipping"
    elif [[ "$state" == "false" ]]; then
        docker start "$DB_CONTAINER" >/dev/null
        log "Database container '${DB_CONTAINER}' restarted"
    else
        docker run -d \
            --name "$DB_CONTAINER" \
            --network "$NETWORK_NAME" \
            -e POSTGRES_USER="$POSTGRES_USER" \
            -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
            -e POSTGRES_DB="$POSTGRES_DB" \
            -v "${VOLUME_NAME}:/var/lib/postgresql" \
            "$POSTGRES_IMAGE" >/dev/null
        log "Database container '${DB_CONTAINER}' started"
    fi
}
wait_for_database() {
    local retries="${DB_WAIT_RETRIES:-30}"
    log "Waiting for database to be ready..."
    for ((i = 1; i <= retries; i++)); do
        if docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
            log "Database is ready (attempt ${i}/${retries})"
            return 0
        fi
        sleep 1
    done
    log "ERROR: database was not ready after ${retries} seconds"
    exit 1
}
build_app_image() {
    log "Building application image '${APP_IMAGE}:${APP_TAG}'..."
    docker build -t "${APP_IMAGE}:${APP_TAG}" "$PROJECT_ROOT"
    log "Application image built"
}
run_app() {
    # Remove an old app container first so the script stays idempotent.
    docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true

    log "Running application container '${APP_CONTAINER}'..."
    docker run --rm \
        --name "$APP_CONTAINER" \
        --network "$NETWORK_NAME" \
        -e DB_HOST="$DB_CONTAINER" \
        -e DB_PORT="$POSTGRES_PORT" \
        -e DB_USER="$POSTGRES_USER" \
        -e DB_PASSWORD="$POSTGRES_PASSWORD" \
        -e DB_NAME="$POSTGRES_DB" \
        "${APP_IMAGE}:${APP_TAG}" "$@"
}
main() {
    log "Starting SIS environment..."
    load_env
    create_network
    create_volume
    start_database
    wait_for_database
    build_app_image
    run_app --help
    log "SIS environment is up."
}

main "$@"
