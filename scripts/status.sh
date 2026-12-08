#!/usr/bin/env bash
# status.sh - Shows the status of the SIS containers, network and volume.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[status.sh] ERROR: status.sh failed with exit code ${exit_code}"
    fi
}
trap cleanup EXIT

load_env() {
    if [[ ! -f "$ENV_FILE" ]]; then
        echo "[status.sh] ERROR: ${ENV_FILE} not found. Copy .env.example to .env first."
        exit 1
    fi
    set -a
    # shellcheck source=/dev/null
    source "$ENV_FILE"
    set +a
}

container_status() {
    local name="$1"
    local status="not created"
    if docker inspect "$name" >/dev/null 2>&1; then
        status="$(docker inspect -f '{{.State.Status}}' "$name")"
    fi
    printf "  %-20s %s\n" "$name" "$status"
}

exists() {
    local kind="$1" name="$2"
    if docker "$kind" inspect "$name" >/dev/null 2>&1; then
        printf "  %-20s %s\n" "$name" "exists"
    else
        printf "  %-20s %s\n" "$name" "missing"
    fi
}

db_ready() {
    if docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        printf "  %-20s %s\n" "$DB_CONTAINER" "accepting connections"
    else
        printf "  %-20s %s\n" "$DB_CONTAINER" "not ready"
    fi
}

image_status() {
    local image="${APP_IMAGE}:${APP_TAG}"
    if docker image inspect "$image" >/dev/null 2>&1; then
        printf "  %-20s %s\n" "$image" "built"
    else
        printf "  %-20s %s\n" "$image" "not built"
    fi
}

main() {
    load_env
    echo "=== SIS status ==="
    echo "Containers:"
    container_status "$DB_CONTAINER"
    container_status "$APP_CONTAINER"
    echo "Network:"
    exists network "$NETWORK_NAME"
    echo "Volume:"
    exists volume "$VOLUME_NAME"
    echo "Database:"
    db_ready
    echo "Image:"
    image_status
}

main "$@"
