#!/usr/bin/env bash
# stop.sh - Stops and removes the SIS containers and network.
# The database volume is NOT removed (use reset.sh for that).
#
# NOTE: Week 1 skeleton. Implemented in Week 2.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
    echo "[stop.sh] $(date '+%Y-%m-%d %H:%M:%S') $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "ERROR: stop.sh failed with exit code ${exit_code}"
    fi
}
trap cleanup EXIT

load_env() {
    if [[ -f "$ENV_FILE" ]]; then
        set -a
        # shellcheck source=/dev/null
        source "$ENV_FILE"
        set +a
    fi
}

remove_container() {
    local name="$1"
    if docker inspect "$name" >/dev/null 2>&1; then
        docker rm -f "$name" >/dev/null
        log "Container '${name}' stopped and removed"
    else
        log "Container '${name}' does not exist, skipping"
    fi
}
remove_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        docker network rm "$NETWORK_NAME" >/dev/null
        log "Network '${NETWORK_NAME}' removed"
    else
        log "Network '${NETWORK_NAME}' does not exist, skipping"
    fi
}
main() {
    log "Stopping SIS environment..."
    load_env
    remove_container "$APP_CONTAINER"
    remove_container "$DB_CONTAINER"
    remove_network
     log "Done. Volume '${VOLUME_NAME}' is kept (data is safe)."
}

main "$@"
