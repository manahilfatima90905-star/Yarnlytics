#!/bin/sh
set -eu
: "${DEMO_USER:=demo}"
: "${DEMO_PASSWORD:?Set DEMO_PASSWORD in Railway variables}"
export DEMO_USER
export DEMO_HASH="$(caddy hash-password --plaintext "$DEMO_PASSWORD")"
DATA="${RAILWAY_VOLUME_MOUNT_PATH:-/data}"
mkdir -p "$DATA"
if [ ! -f "$DATA/YARNLYTICS.db" ]; then cp /app/seed.db "$DATA/YARNLYTICS.db"; fi
/app/YarnlyticsAPI "$DATA/YARNLYTICS.db" 8081 &
api=$!
trap 'kill "$api" 2>/dev/null || true' EXIT
caddy run --config /app/Caddyfile --adapter caddyfile &
proxy=$!
trap 'kill "$api" "$proxy" 2>/dev/null || true' TERM INT
while kill -0 "$api" 2>/dev/null && kill -0 "$proxy" 2>/dev/null; do sleep 1; done
kill "$api" "$proxy" 2>/dev/null || true
exit 1
