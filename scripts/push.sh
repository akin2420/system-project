#!/usr/bin/env bash
# push.sh - Tags and pushes the application image to Docker Hub.
#
# Usage:
#   ./scripts/push.sh            # pushes the image as :latest
#   ./scripts/push.sh v0.2       # pushes the image as :v0.2 and :latest
#
# Requires: docker login (run once before using this script)

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
    echo "[push.sh] $(date '+%Y-%m-%d %H:%M:%S') $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "ERROR: push.sh failed with exit code ${exit_code}"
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

check_image() {
    if ! docker image inspect "${APP_IMAGE}:${APP_TAG}" >/dev/null 2>&1; then
        log "ERROR: image ${APP_IMAGE}:${APP_TAG} not found. Run ./scripts/start.sh first."
        exit 1
    fi
}

push_tag() {
    local tag="$1"
    if [[ "$tag" != "$APP_TAG" ]]; then
        docker tag "${APP_IMAGE}:${APP_TAG}" "${APP_IMAGE}:${tag}"
    fi
    log "Pushing ${APP_IMAGE}:${tag}..."
    docker push "${APP_IMAGE}:${tag}"
}

main() {
    local version="${1:-}"
    load_env
    check_image
    if [[ -n "$version" ]]; then
        push_tag "$version"
    fi
    push_tag latest
    log "Done. https://hub.docker.com/r/${APP_IMAGE}"
}

main "$@"
