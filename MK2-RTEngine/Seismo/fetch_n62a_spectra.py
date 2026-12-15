#!/usr/bin/env python3
"""Low-frequency + up-to-5 Hz ground velocity spectra of public station N4.N62A
(Caumsett State Park, Huntington NY, ~50 km from Upton), plotted vs. time.

Uses the 100 sps broadband channels HHZ/HH1/HH2 from the EarthScope (IRIS) FDSN
services. Each day is downloaded, reduced to hourly Welch spectra and
response-corrected to ground velocity in the frequency domain; only those (a few kB/day) are cached in n62a_HH_spec/, the raw
~40 MB/day is discarded. Re-runs only process new days.

Output: n62a_spectra_<days>d.png
  * hourly velocity spectrogram per component, 0.005 - 5 Hz, log frequency
  * hourly band-limited RMS velocity per component

Run:  ~/.venvs/seismo/bin/python fetch_n62a_spectra.py [days (default 120)]
"""
import os, sys, datetime as dt
import numpy as np
from scipy.signal import welch
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import matplotlib.dates as mdates
from obspy import UTCDateTime, read_inventory
from obspy.clients.fdsn import Client
from obspy.clients.fdsn.header import FDSNNoDataException

NET, STA, LOC, CHA = 'N4', 'N62A', '00', 'HH?'
DAYS   = int(sys.argv[1]) if len(sys.argv) > 1 else 120
HERE   = os.path.dirname(os.path.abspath(__file__))
CACHE  = os.path.join(HERE, 'n62a_HH_spec')
OUTPNG = os.path.join(HERE, f'n62a_spectra_{DAYS}d.png')
FMIN, FMAX = 0.005, 5.0
NPERSEG = 32768                               # 328 s at 100 sps -> df = 0.003 Hz
FBINS = np.geomspace(FMIN, FMAX, 161)         # 160 log-spaced display bins
BANDS = [(0.005, 0.05, 'long period 0.005-0.05 Hz'),
         (0.05, 0.1,   'primary microseism 0.05-0.1 Hz'),
         (0.1, 0.5,    'secondary microseism 0.1-0.5 Hz'),
         (0.5, 1.0,    '0.5-1 Hz'),
         (1.0, 5.0,    '1-5 Hz (local / cultural)')]
WIN = 3600
COMPS = [('HHZ', 'Z vertical'), ('HH1', 'H1 (N)'), ('HH2', 'H2 (E)')]
NB = len(FBINS) - 1

os.makedirs(CACHE, exist_ok=True)
client = Client('https://service.earthscope.org')
end   = UTCDateTime(dt.datetime.utcnow().date())
start = end - DAYS * 86400

inv_file = os.path.join(CACHE, 'inventory.xml')
if not os.path.exists(inv_file):
    client.get_stations(network=NET, station=STA, location=LOC, channel=CHA,
                        level='response').write(inv_file, format='STATIONXML')
inv = read_inventory(inv_file)


_resp = {}
def resp2(seed_id, t, f):
    """|H(f)|^2 of the instrument (counts per m/s), evaluated at the Welch frequencies."""
    r = inv.get_response(seed_id, t)
    key = (seed_id, str(r.instrument_sensitivity.value))
    if key not in _resp:
        h = r.get_evalresp_response_for_frequencies(np.maximum(f, 1e-4), output='VEL')
        _resp[key] = np.abs(h) ** 2
    return _resp[key]


def process_day(day):
    """Return dict cha -> (psd[24,NB], rms[24,len(BANDS)]) in um/s units, NaN where no data."""
    out = {c: (np.full((24, NB), np.nan), np.full((24, len(BANDS)), np.nan)) for c, _ in COMPS}
    try:
        st = client.get_waveforms(NET, STA, LOC, CHA, day, day + 86400)
    except FDSNNoDataException:
        return out, 'no data'
    st.merge(fill_value=None)
    st = st.split()
    st = st.select(sampling_rate=100.0)
    for cha, _ in COMPS:
        psd, rms = out[cha]
        for h in range(24):
            t0 = day + h * WIN
            seg = [tr for tr in st.select(channel=cha).slice(t0, t0 + WIN) if tr.stats.npts > 0.9 * WIN * 100]
            if not seg:
                continue
            tr = seg[0]
            x = tr.data.astype(np.float64)                             # raw counts
            f, p = welch(x, fs=100.0, nperseg=NPERSEG, noverlap=NPERSEG // 2, detrend='linear')
            p = p / resp2(tr.id, t0, f) * 1e12                          # counts^2/Hz -> (um/s)^2/Hz
            idx = np.digitize(f, FBINS) - 1
            ok = (idx >= 0) & (idx < NB)
            cnt = np.bincount(idx[ok], minlength=NB)
            binned = np.bincount(idx[ok], weights=p[ok], minlength=NB) / np.maximum(cnt, 1)
            # bins narrower than the Welch resolution (low f): interpolate in log-log
            fc = np.sqrt(FBINS[:-1] * FBINS[1:])
            interp = 10 ** np.interp(np.log10(fc), np.log10(f[1:]), np.log10(p[1:]))
            psd[h] = np.where(cnt > 0, binned, interp)
            df = f[1] - f[0]
            rms[h] = [np.sqrt(p[(f >= lo) & (f < hi)].sum() * df) for lo, hi, _ in BANDS]
        out[cha] = (psd, rms)
    return out, f'{len(st)} traces'


# ---- process / load days ----------------------------------------------------------
times, psd, rms = [], {c: [] for c, _ in COMPS}, {c: [] for c, _ in COMPS}
day = start
while day < end:
    fn = os.path.join(CACHE, day.strftime('%Y-%m-%d') + '.npz')
    if os.path.exists(fn):
        z = np.load(fn)
        res = {c: (z[c + '_psd'], z[c + '_rms']) for c, _ in COMPS}
    else:
        res, msg = process_day(day)
        if day + 86400 <= UTCDateTime() - 3 * 3600:        # cache only complete, settled days
            np.savez_compressed(fn, **{c + '_psd': res[c][0] for c, _ in COMPS},
                                **{c + '_rms': res[c][1] for c, _ in COMPS})
        print(day.date, msg, flush=True)
    for h in range(24):
        times.append((day + h * WIN + WIN / 2).datetime)
    for c, _ in COMPS:
        psd[c].append(res[c][0]); rms[c].append(res[c][1])
    day += 86400

times = np.array(times)
fc = np.sqrt(FBINS[:-1] * FBINS[1:])

# ---- plot ---------------------------------------------------------------------------
fig, ax2d = plt.subplots(4, 2, figsize=(16, 16), sharex='col',
                         gridspec_kw={'height_ratios': [1, 1, 1, 1.2], 'width_ratios': [60, 1]})
axes, caxes = ax2d[:, 0], ax2d[:, 1]
caxes[3].axis('off')
for ax, cax, (cha, label) in zip(axes[:3], caxes[:3], COMPS):
    A = np.log10(np.sqrt(np.vstack(psd[cha]).T))                        # log10 um/s/sqrt(Hz)
    pc = ax.pcolormesh(times, fc, A, shading='nearest', cmap='turbo',
                       vmin=np.nanpercentile(A, 2), vmax=np.nanpercentile(A, 99.5))
    ax.set_yscale('log'); ax.set_ylabel('Hz'); ax.set_ylim(FMIN, FMAX)
    ax.set_title(f'{NET}.{STA} {cha} {label}: velocity spectrum  log10(µm/s/√Hz), hourly')
    fig.colorbar(pc, cax=cax)
colors = {'HHZ': 'tab:blue', 'HH1': 'tab:orange', 'HH2': 'tab:green'}
bandstyles = ['-', '--', ':', '-.', (0, (1, 3))]
for cha, label in COMPS:
    R = np.vstack(rms[cha])
    for i, (lo, hi, bl) in enumerate(BANDS):
        axes[3].plot(times, R[:, i], linestyle=bandstyles[i], color=colors[cha], lw=0.7,
                     label=f'{cha} {bl}')
axes[3].set_yscale('log'); axes[3].set_ylabel('RMS velocity µm/s (hourly)')
axes[3].set_title('Band-limited RMS ground velocity')
axes[3].legend(ncol=3, fontsize=7, loc='upper left'); axes[3].grid(alpha=0.3, which='both')
axes[3].xaxis.set_major_formatter(mdates.DateFormatter('%Y-%m-%d'))
fig.suptitle(f'{NET}.{STA} Caumsett State Park, Huntington NY - ground velocity 0.005-5 Hz, '
             f'{start.date} to {end.date} (UTC)', fontsize=13)
fig.tight_layout()
fig.savefig(OUTPNG, dpi=110)
print('saved', OUTPNG)
