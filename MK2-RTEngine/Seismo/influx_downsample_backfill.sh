#!/bin/bash
# One-time backfill of seismo.ds.* downsampled measurements from raw autogen data.
# Works newest -> oldest in CHUNK-hour slices so recent ranges become usable first.
# Safe to re-run / interrupt: rewriting identical points is idempotent.
# Usage: [ONLY=data,event,rft_vlf,rft] influx_downsample_backfill.sh [start_iso (default: now)] [stop_iso (default 2024-04-22)]
# ONLY limits the backfill to a comma-separated list of table groups (default: all).
# Note: raw "data" (2.1M points/h) reads at ~1 h per day of history from disk on the Pi;
# the other groups together take ~30 s per day.

CHUNK_H=6
END=$(date -u -d "${1:-now}" +%s)
STOP=$(date -u -d "${2:-2024-04-22T00:00:00Z}" +%s)
END=$(( END / 3600 * 3600 ))

want() { [ -z "$ONLY" ] || [[ ",$ONLY," == *",$1,"* ]]; }
q() { influx -database seismo -execute "$1" > /dev/null || echo "FAILED: $1"; }

while [ "$END" -gt "$STOP" ]; do
  BEG=$(( END - CHUNK_H * 3600 ))
  T="time >= ${BEG}s AND time < ${END}s"
  echo "$(date '+%F %T') backfilling $(date -u -d @$BEG '+%F %H:%M') .. $(date -u -d @$END '+%F %H:%M')"
  want data && q "SELECT max(\"acc\") AS \"acc_max\" INTO \"ds\".\"data_10s\" FROM \"autogen\".\"data\" WHERE \"acc\" < 2 AND $T GROUP BY time(10s), \"accId\""
  want data && q "SELECT min(\"acc\") AS \"acc_min\" INTO \"ds\".\"data_10s\" FROM \"autogen\".\"data\" WHERE \"acc\" > -2 AND $T GROUP BY time(10s), \"accId\""
  want data && q "SELECT max(\"vel\") AS \"vel_max\" INTO \"ds\".\"data_10s\" FROM \"autogen\".\"data\" WHERE \"vel\" < 1 AND $T GROUP BY time(10s), \"accId\""
  want event && q "SELECT max(\"max\") AS \"max_max\" INTO \"ds\".\"event_10s\" FROM \"autogen\".\"event\" WHERE \"max\" < 2 AND $T GROUP BY time(10s), \"accId\""
  want event && q "SELECT min(\"min\") AS \"min_min\" INTO \"ds\".\"event_10s\" FROM \"autogen\".\"event\" WHERE \"min\" > -2 AND $T GROUP BY time(10s), \"accId\""
  want event && q "SELECT max(\"thauto\") AS \"thauto_max\" INTO \"ds\".\"event_10s\" FROM \"autogen\".\"event\" WHERE \"thauto\" < 2 AND $T GROUP BY time(10s), \"accId\""
  want event && q "SELECT mean(\"velmax\") AS \"velmax_mean\", max(\"velmax\") AS \"velmax_max\" INTO \"ds\".\"event_10s\" FROM \"autogen\".\"event\" WHERE \"velmax\" < 1 AND $T GROUP BY time(10s), \"accId\""
  want rft_vlf && q "SELECT max(\"mag_vel\") AS \"mag_vel_max\", max(\"mag_acc\") AS \"mag_acc_max\", mean(\"mag_vel\") AS \"mag_vel_mean\", mean(\"mag_acc\") AS \"mag_acc_mean\" INTO \"ds\".\"rft_vlf_5m\" FROM \"autogen\".\"rft_vlf_data\" WHERE \"mag_vel\" < 0.01 AND $T GROUP BY time(5m), \"accId\", \"frq\""
  want rft && q "SELECT max(\"mag_vel\") AS \"mag_vel_max\", max(\"mag_acc\") AS \"mag_acc_max\", mean(\"mag_vel\") AS \"mag_vel_mean\", mean(\"mag_acc\") AS \"mag_acc_mean\" INTO \"ds\".\"rft_5m\" FROM \"autogen\".\"rft_data\" WHERE \"mag_vel\" < 10 AND $T GROUP BY time(5m), \"accId\", \"frq\""
  END=$BEG
done
echo "$(date '+%F %T') backfill done"
