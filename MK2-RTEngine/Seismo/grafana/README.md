# Grafana dashboards for the MK2 seismometer

`mk2_seismo_rpi_cl.py` writes the accelerometer data, events and spectra (`rft_data`,
`rft_vlf_data`) to the InfluxDB 1.x database `seismo`. These dashboards display that data:

| file | uid | |
|---|---|---|
| `dashboards/accelerometer_1L39_spectral_map_vlf.json` | `ag0a43bGz` | uses the downsampled `ds.*` measurements (fast over long ranges) |
| `dashboards/accelerometer_1L39_spectral_map_vlf_raw.json` | `cg6l2aeuxzy0wb` | full-resolution raw data |

## Install

```sh
# fresh machine: also create the database, the "ds" retention policy and the continuous queries
./setup_grafana.sh --with-influx

# dashboards (and missing datasources) only
./setup_grafana.sh

# remote Grafana, token auth, into a folder
GRAFANA_TOKEN=glsa_... ./setup_grafana.sh -g http://host:3000 -i http://influxhost:8086 -f "Seismo"

./setup_grafana.sh --dry-run    # show what would be done
./setup_grafana.sh --help
```

The script needs `curl` and `python3`, plus the `influx` CLI for `--with-influx`. It asks
for the Grafana admin password unless `GRAFANA_PASSWORD` or `GRAFANA_TOKEN` is set.
The two InfluxDB datasources the dashboards reference (uids `OHy6L3JMk`, `ffhs9bynozg1sa`)
are created only when missing. Re-running is safe: dashboards are replaced, and Grafana
keeps the old versions in their history.

To fill the downsampled `ds.*` measurements from raw data recorded before the
continuous queries existed, run `../influx_downsample_backfill.sh` (slow on a Pi: see its header).
