# MK2 RTEngine seismometer (Raspberry Pi)

Self-contained snapshot of the seismometer station: the DSP sources, the Python
host modules and the logger, as running on the Pi. It is a **stripped version** of the
RTEngine in the parent directory: the BiQuad filter task is not needed here and is left
out, so the DSP data layout (`main_dataexchange.h`, `fmt_analog` / `ii_analog_*` in
`mk2_rtengine_controlclass.py`) differs from the parent version. Always use the DSP
build and the Python modules from this folder together; do not mix them with the
parent directory's files.

## Contents

| | |
|---|---|
| `mk2_seismo_rpi_cl.py` | logger / scope GUI: reads the accelerometers from the MK2 and writes to InfluxDB `seismo` (set the InfluxDB password, if any, in the commented `InfluxWriter(...)` line) |
| `mk2_rtengine_controlclass.py`, `scopewidget.py`, `meterwidget.py`, `*.png`, `*.svg` | host-side modules and graphics for the stripped DSP layout |
| `*.c`, `*.h`, `*.asm`, `*.cmd`, `*.lib`, `Makefile*`, `Analog_16_support/` | DSP sources; `make` builds `dsp_rte_MK2_A810.out` (needs TI C5500 CGT 4.2.3 in `/opt/TI`) |
| `influx_downsample_setup.iql`, `influx_downsample_backfill.sh` | InfluxDB `ds` retention policy, continuous queries and one-time backfill |
| `grafana/` | dashboards and `setup_grafana.sh` installer, see `grafana/README.md` |
| `fetch_n62a_lowfreq.py`, `fetch_n62a_spectra.py` | reference spectra from public station N4.N62A |

## Run

```sh
cd Seismo        # the modules and graphics are loaded from the current directory
./mk2_seismo_rpi_cl.py
```
