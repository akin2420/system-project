#!/usr/bin/env bash
# reset.sh - Removes everything: containers, network AND the database volume.
# WARNING: all student data is deleted. Idempotent: safe to run multiple times.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
    echo "[reset.sh] $(date '+%Y-%m-%d %H:%M:%S') $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "ERROR: reset.sh failed with exit code ${exit_code}"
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

remove_volume() {
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        docker volume rm "$VOLUME_NAME" >/dev/null
        log "Volume '${VOLUME_NAME}' removed (all data deleted)"
    else
        log "Volume '${VOLUME_NAME}' does not exist, skipping"
    fi
}

main() {
    log "Resetting SIS environment..."
    load_env
    "${SCRIPT_DIR}/stop.sh"
    remove_volume
    log "Done. Run ./scripts/start.sh to start from scratch."
}

main "$@"
