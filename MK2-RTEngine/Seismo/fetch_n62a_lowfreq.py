#!/usr/bin/env python3
"""Fetch low-frequency 3-component velocity data from public station N4.N62A
(Caumsett State Park, Huntington NY, ~50 km from Upton) and plot it vs. time.

Channels LHZ/LH1/LH2 (1 sample/s broadband velocity), instrument response removed
to ground velocity, analysed 0.005 - 0.45 Hz:
  * spectrogram (hourly Welch PSD) per component, in um/s per sqrt(Hz), log frequency
  * hourly RMS velocity in three bands per component

Data comes from the EarthScope (IRIS) FDSN web services and is cached per day in
n62a_LH_cache/, so re-runs only download new days.

Run with the obspy venv:  ~/.venvs/seismo/bin/python fetch_n62a_lowfreq.py [days (default 120)]
"""
import os, sys, datetime as dt
import numpy as np
from scipy.signal import welch
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import matplotlib.dates as mdates
from obspy import UTCDateTime, read, read_inventory, Stream
from obspy.clients.fdsn import Client

NET, STA, LOC, CHA = 'N4', 'N62A', '00', 'LH?'
DAYS   = int(sys.argv[1]) if len(sys.argv) > 1 else 120
HERE   = os.path.dirname(os.path.abspath(__file__))
CACHE  = os.path.join(HERE, 'n62a_LH_cache')
OUTPNG = os.path.join(HERE, f'n62a_lowfreq_{DAYS}d.png')
PREFILT = (0.002, 0.004, 0.45, 0.49)          # Hz, taper for response removal
BANDS = [(0.005, 0.05, 'long period 0.005-0.05 Hz'),
         (0.05, 0.1,   'primary microseism 0.05-0.1 Hz'),
         (0.1, 0.45,   'secondary microseism 0.1-0.45 Hz')]
WIN = 3600                                    # s per spectral / RMS step
COMPS = [('Z', 'LHZ', 'Z vertical'), ('1', 'LH1', 'H1 (N)'), ('2', 'LH2', 'H2 (E)')]

os.makedirs(CACHE, exist_ok=True)
client = Client('https://service.earthscope.org')

end   = UTCDateTime(dt.datetime.utcnow().date())          # midnight today (UTC)
start = end - DAYS * 86400

inv_file = os.path.join(CACHE, 'inventory.xml')
if not os.path.exists(inv_file):
    client.get_stations(network=NET, station=STA, location=LOC, channel=CHA,
                        level='response').write(inv_file, format='STATIONXML')
inv = read_inventory(inv_file)

# ---- download / load day files, compute hourly spectra -----------------------
times, spec, rms = [], {c[0]: [] for c in COMPS}, {c[0]: [] for c in COMPS}
freqs = None
day = start
while day < end:
    fn = os.path.join(CACHE, day.strftime('%Y-%m-%d') + '.mseed')
    if not os.path.exists(fn):
        try:
            st = client.get_waveforms(NET, STA, LOC, CHA, day, day + 86400)
            st.write(fn, format='MSEED')
            print('downloaded', os.path.basename(fn), len(st), 'traces', flush=True)
        except Exception as e:                       # no data that day
            print('no data', day.date, type(e).__name__, flush=True)
            open(fn, 'wb').close()
    st = read(fn) if os.path.getsize(fn) else Stream()
    if len(st):
        st.merge(fill_value=None)
        st = st.split()                               # contiguous pieces only
        st.detrend('demean'); st.detrend('linear'); st.taper(0.02)
        st.remove_response(inventory=inv, output='VEL', pre_filt=PREFILT, water_level=None)
    for h in range(24):
        t0 = day + h * WIN
        times.append(t0.datetime + dt.timedelta(seconds=WIN / 2))
        for comp, cha, _ in COMPS:
            seg = st.select(channel=cha).slice(t0, t0 + WIN)
            seg = [tr for tr in seg if tr.stats.npts > 0.9 * WIN]
            if not seg:
                spec[comp].append(None); rms[comp].append([np.nan] * len(BANDS)); continue
            x = seg[0].data.astype(float) * 1e6                    # m/s -> um/s
            f, p = welch(x, fs=seg[0].stats.sampling_rate, nperseg=1024, noverlap=512)
            freqs = f
            spec[comp].append(p)
            df = f[1] - f[0]
            rms[comp].append([np.sqrt(p[(f >= lo) & (f < hi)].sum() * df) for lo, hi, _ in BANDS])
    day += 86400

if freqs is None:
    sys.exit('no data retrieved')
times = np.array(times)
fsel = (freqs >= BANDS[0][0]) & (freqs <= BANDS[-1][1])

# ---- plot ---------------------------------------------------------------------
fig, ax2d = plt.subplots(4, 2, figsize=(16, 15), sharex='col',
                         gridspec_kw={'height_ratios': [1, 1, 1, 1.1], 'width_ratios': [60, 1]})
axes, caxes = ax2d[:, 0], ax2d[:, 1]
caxes[3].axis('off')
for ax, cax, (comp, cha, label) in zip(axes[:3], caxes[:3], COMPS):
    S = np.array([s[fsel] if s is not None else np.full(fsel.sum(), np.nan) for s in spec[comp]]).T
    asd = np.sqrt(S)                                                # um/s/sqrt(Hz)
    pc = ax.pcolormesh(times, freqs[fsel], np.log10(asd), shading='nearest', cmap='turbo',
                       vmin=np.nanpercentile(np.log10(asd), 2), vmax=np.nanpercentile(np.log10(asd), 99.5))
    ax.set_yscale('log'); ax.set_ylabel('Hz')
    ax.set_title(f'{NET}.{STA} {cha} {label}: velocity spectrum  log10(µm/s/√Hz), hourly')
    fig.colorbar(pc, cax=cax)
colors = {'Z': 'tab:blue', '1': 'tab:orange', '2': 'tab:green'}
styles = ['-', '--', ':']
for comp, cha, label in COMPS:
    R = np.array(rms[comp])
    for i, (lo, hi, bl) in enumerate(BANDS):
        axes[3].plot(times, R[:, i], styles[i], color=colors[comp], lw=0.8, label=f'{cha} {bl}')
axes[3].set_yscale('log'); axes[3].set_ylabel('RMS velocity µm/s (hourly)')
axes[3].set_title('Band-limited RMS ground velocity')
axes[3].legend(ncol=3, fontsize=8, loc='upper left'); axes[3].grid(alpha=0.3, which='both')
axes[3].xaxis.set_major_formatter(mdates.DateFormatter('%Y-%m-%d'))
fig.suptitle(f'{NET}.{STA} Caumsett State Park, Huntington NY - low frequency ground velocity, '
             f'{start.date} to {end.date} (UTC)', fontsize=13)
fig.tight_layout()
fig.savefig(OUTPNG, dpi=110)
print('saved', OUTPNG)
