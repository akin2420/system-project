#!/usr/bin/env bash
# test.sh - Builds the tests and runs them in a container on the SIS network,
# so the integration tests can reach the PostgreSQL container.
# Requires ./scripts/start.sh to be run first.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
    echo "[test.sh] $(date '+%Y-%m-%d %H:%M:%S') $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "ERROR: tests failed (exit code ${exit_code})"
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
}

check_database() {
    if [[ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER" 2>/dev/null || true)" != "true" ]]; then
        log "ERROR: database container '${DB_CONTAINER}' is not running. Run ./scripts/start.sh first."
        exit 1
    fi
}

main() {
    load_env
    check_database

    log "Building test image (build stage)..."
    docker build --target build -t "${APP_IMAGE}:build" "$PROJECT_ROOT"

    log "Running unit and integration tests..."
    docker run --rm \
        --network "$NETWORK_NAME" \
        -e DB_HOST="$DB_CONTAINER" \
        -e DB_PORT="$POSTGRES_PORT" \
        -e DB_USER="$POSTGRES_USER" \
        -e DB_PASSWORD="$POSTGRES_PASSWORD" \
        -e DB_NAME="$POSTGRES_DB" \
        "${APP_IMAGE}:build" \
        ctest --test-dir build --output-on-failure

    log "All tests passed."
}

main "$@"
