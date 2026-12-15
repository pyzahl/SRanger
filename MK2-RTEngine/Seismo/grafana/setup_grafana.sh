#!/bin/bash
# Install the MK2 seismo Grafana dashboards (and the InfluxDB datasources they use)
# into a running Grafana instance through its HTTP API.
#
# Usage: setup_grafana.sh [options]
#   -g, --grafana URL     Grafana base URL            (default: $GRAFANA_URL or http://localhost:3000)
#   -u, --user NAME       Grafana admin user          (default: $GRAFANA_USER or admin)
#                         password from $GRAFANA_PASSWORD, else prompted;
#                         or set $GRAFANA_TOKEN (service account token) instead of user/password
#   -i, --influx URL      InfluxDB URL for the datasources (default: http://localhost:8086)
#   -d, --db NAME         InfluxDB database           (default: seismo)
#   -f, --folder NAME     put the dashboards in this Grafana folder (created if missing;
#                         default: the General folder)
#       --with-influx     also create the InfluxDB database, the "ds" retention policy and
#                         the downsampling continuous queries (../influx_downsample_setup.iql),
#                         using the local `influx` 1.x CLI
#       --no-datasources  do not create datasources, only import dashboards
#       --no-overwrite    fail on dashboards that already exist instead of replacing them
#                         (a replaced dashboard keeps its old versions in Grafana's history)
#   -n, --dry-run         print what would be sent, change nothing
#   -h, --help
#
# Datasources: the dashboards reference two InfluxDB (InfluxQL) datasources by uid,
# OHy6L3JMk and ffhs9bynozg1sa. Each is created, pointing at --influx/--db, only if no
# datasource with that uid exists yet; existing ones are left untouched.
# InfluxDB credentials for the datasources, if InfluxDB needs them: $INFLUX_USER, $INFLUX_PASSWORD.
#
# Requires: bash, curl, python3.

set -u
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
DASH_DIR="$HERE/dashboards"
IQL="$HERE/../influx_downsample_setup.iql"

GRAFANA_URL=${GRAFANA_URL:-http://localhost:3000}
GRAFANA_USER=${GRAFANA_USER:-admin}
INFLUX_URL=http://localhost:8086
INFLUX_DB=seismo
FOLDER=""
WITH_INFLUX=0
DATASOURCES=1
OVERWRITE=true
DRY=0

# uid -> datasource name (names must be unique in Grafana)
DS_UIDS=(OHy6L3JMk ffhs9bynozg1sa)
DS_NAMES=("InfluxDB seismo" "InfluxDB seismo (panels)")

usage() { sed -n '2,/^$/p' "$0" | sed 's/^# \{0,1\}//'; exit "${1:-0}"; }
die() { echo "ERROR: $*" >&2; exit 1; }

while [ $# -gt 0 ]; do
  case "$1" in
    -g|--grafana) GRAFANA_URL=$2; shift ;;
    -u|--user) GRAFANA_USER=$2; shift ;;
    -i|--influx) INFLUX_URL=$2; shift ;;
    -d|--db) INFLUX_DB=$2; shift ;;
    -f|--folder) FOLDER=$2; shift ;;
    --with-influx) WITH_INFLUX=1 ;;
    --no-datasources) DATASOURCES=0 ;;
    --no-overwrite) OVERWRITE=false ;;
    -n|--dry-run) DRY=1 ;;
    -h|--help) usage 0 ;;
    *) echo "unknown option: $1" >&2; usage 1 ;;
  esac
  shift
done
GRAFANA_URL=${GRAFANA_URL%/}

command -v curl >/dev/null || die "curl not found"
command -v python3 >/dev/null || die "python3 not found"
ls "$DASH_DIR"/*.json >/dev/null 2>&1 || die "no dashboards in $DASH_DIR"

TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

# ---------------------------------------------------------------- InfluxDB (optional)
if [ "$WITH_INFLUX" = 1 ]; then
  command -v influx >/dev/null || die "--with-influx needs the influx 1.x CLI"
  [ -f "$IQL" ] || die "missing $IQL"
  echo "== InfluxDB: database '$INFLUX_DB', retention policy 'ds', continuous queries"
  run_iql() {
    if [ "$DRY" = 1 ]; then echo "  would run: $1"; return; fi
    out=$(influx -execute "$1" 2>&1)
    if [ $? -ne 0 ] || [ -n "$out" ]; then
      case "$out" in
        *"already exists"*) echo "  exists: ${1:0:70}..." ;;
        *) echo "  FAILED: $1"; echo "    $out" ;;
      esac
    else
      echo "  ok: ${1:0:70}..."
    fi
  }
  run_iql "CREATE DATABASE \"$INFLUX_DB\""
  while IFS= read -r line; do
    [ -z "${line// }" ] && continue
    case "$line" in \#*|--*) continue ;; esac
    run_iql "${line//\"seismo\"/\"$INFLUX_DB\"}"
  done < "$IQL"
  echo "  (to fill the ds.* measurements from existing raw data, run ../influx_downsample_backfill.sh)"
fi

# ---------------------------------------------------------------- Grafana API helpers
AUTH=()
if [ -n "${GRAFANA_TOKEN:-}" ]; then
  AUTH=(-H "Authorization: Bearer $GRAFANA_TOKEN")
elif [ "$DRY" = 0 ]; then
  if [ -z "${GRAFANA_PASSWORD:-}" ]; then
    read -r -s -p "Grafana password for '$GRAFANA_USER' at $GRAFANA_URL: " GRAFANA_PASSWORD; echo
  fi
  AUTH=(-u "$GRAFANA_USER:$GRAFANA_PASSWORD")
fi

# api METHOD PATH [JSON_FILE] -> prints HTTP status, response body in $TMP/resp
api() {
  local args=(-s -o "$TMP/resp" -w '%{http_code}' -X "$1" "${AUTH[@]}" -H 'Content-Type: application/json')
  [ -n "${3:-}" ] && args+=(--data-binary "@$3")
  curl "${args[@]}" "$GRAFANA_URL$2"
}
resp_msg() { python3 -I -c 'import json,sys
try: print(json.load(open(sys.argv[1])).get("message",""))
except Exception: print(open(sys.argv[1]).read()[:200])' "$TMP/resp"; }

if [ "$DRY" = 0 ]; then
  code=$(curl -s -o "$TMP/resp" -w '%{http_code}' "$GRAFANA_URL/api/health")
  [ "$code" = 200 ] || die "Grafana not reachable at $GRAFANA_URL (HTTP $code)"
  code=$(api GET /api/user)
  [ "$code" = 200 ] || die "Grafana login failed (HTTP $code): $(resp_msg)"
fi

FAIL=0

# ---------------------------------------------------------------- datasources
if [ "$DATASOURCES" = 1 ]; then
  echo "== Grafana datasources -> $INFLUX_URL, database '$INFLUX_DB'"
  for k in "${!DS_UIDS[@]}"; do
    uid=${DS_UIDS[$k]}; name=${DS_NAMES[$k]}
    python3 -I - "$uid" "$name" "$INFLUX_URL" "$INFLUX_DB" > "$TMP/ds.json" <<'EOF'
import json, os, sys
uid, name, url, db = sys.argv[1:5]
ds = {"uid": uid, "name": name, "type": "influxdb", "access": "proxy", "url": url,
      "database": db, "isDefault": False,
      "jsonData": {"dbName": db, "httpMode": "GET", "version": "InfluxQL"}}
if os.environ.get("INFLUX_USER"):
    ds["user"] = os.environ["INFLUX_USER"]
    ds["secureJsonData"] = {"password": os.environ.get("INFLUX_PASSWORD", "")}
print(json.dumps(ds))
EOF
    if [ "$DRY" = 1 ]; then
      echo "  would create if missing: $uid '$name'"; continue
    fi
    code=$(api GET "/api/datasources/uid/$uid")
    if [ "$code" = 200 ]; then
      echo "  exists, left unchanged: $uid"
      continue
    fi
    code=$(api POST /api/datasources "$TMP/ds.json")
    if [ "$code" = 200 ]; then
      echo "  created: $uid '$name'"
    else
      echo "  FAILED to create $uid '$name' (HTTP $code): $(resp_msg)"; FAIL=1
    fi
  done
fi

# ---------------------------------------------------------------- folder
FOLDER_UID=""
if [ -n "$FOLDER" ]; then
  FOLDER_UID=$(python3 -I -c 'import re,sys; print(re.sub(r"[^a-z0-9-]+","-",sys.argv[1].lower()).strip("-")[:40] or "seismo")' "$FOLDER")
  echo "== Grafana folder '$FOLDER' (uid $FOLDER_UID)"
  if [ "$DRY" = 0 ]; then
    code=$(api GET "/api/folders/$FOLDER_UID")
    if [ "$code" != 200 ]; then
      python3 -I -c 'import json,sys; print(json.dumps({"uid":sys.argv[1],"title":sys.argv[2]}))' \
        "$FOLDER_UID" "$FOLDER" > "$TMP/folder.json"
      code=$(api POST /api/folders "$TMP/folder.json")
      [ "$code" = 200 ] || die "could not create folder (HTTP $code): $(resp_msg)"
      echo "  created"
    else
      echo "  exists"
    fi
  fi
fi

# ---------------------------------------------------------------- dashboards
echo "== Grafana dashboards from $DASH_DIR"
for f in "$DASH_DIR"/*.json; do
  python3 -I - "$f" "$OVERWRITE" "$FOLDER_UID" > "$TMP/dash.json" <<'EOF' || { echo "  FAILED to read $f"; FAIL=1; continue; }
import json, sys
f, overwrite, folder = sys.argv[1:4]
d = json.load(open(f))
d = d.get("dashboard", d)          # accept raw dashboards and {"meta","dashboard"} exports
d.pop("id", None)                  # ids are per-instance; dashboards are matched by uid
req = {"dashboard": d, "overwrite": overwrite == "true",
       "message": "installed by setup_grafana.sh"}
if folder:
    req["folderUid"] = folder
print(json.dumps(req))
EOF
  title=$(python3 -I -c 'import json,sys; d=json.load(open(sys.argv[1]))["dashboard"]; print(d["uid"], "-", d["title"])' "$TMP/dash.json")
  if [ "$DRY" = 1 ]; then echo "  would import: $title"; continue; fi
  code=$(api POST /api/dashboards/db "$TMP/dash.json")
  if [ "$code" = 200 ]; then
    url=$(python3 -I -c 'import json,sys; print(json.load(open(sys.argv[1])).get("url",""))' "$TMP/resp")
    echo "  imported: $title  ->  $GRAFANA_URL$url"
  else
    echo "  FAILED: $title (HTTP $code): $(resp_msg)"; FAIL=1
  fi
done

[ "$FAIL" = 0 ] && echo "done." || { echo "finished with errors."; exit 1; }
