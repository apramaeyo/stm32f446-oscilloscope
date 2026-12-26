"""Produce a Markdown table and comparison plot from ten unmodified viewer exports."""
from pathlib import Path
import argparse, csv, math
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

FREQUENCIES = (100,250,500,1000,2000)
BASE = Path(__file__).resolve().parents[1] / 'measurements'

def amplitude(path):
    with path.open(encoding='utf-8-sig',newline='') as f:
        rows = list(csv.DictReader(f))
    if len(rows) != 2048:
        raise ValueError(f'{path.name} needs exactly 2048 data rows')
    times=[float(r['seconds']) for r in rows]
    if any(not math.isfinite(t) or abs(t-i/100000)>1e-8 for i,t in enumerate(times)):
        raise ValueError(f'{path.name} must be a 100 kS/s export starting at time zero')
    codes=[int(r['adc_code']) for r in rows]
    if min(codes)<=0 or max(codes)>=4095:
        raise ValueError(f'{path.name} reached a rail. Check the setup')
    volts=[float(r['volts']) for r in rows]
    if any(not math.isfinite(v) or v<0 or v>3.6 for v in volts):
        raise ValueError(f'{path.name} has invalid voltages')
    vpp=max(volts)-min(volts)
    if vpp < .03: raise ValueError(f'{path.name} has insufficient signal')
    mid=(min(volts)+max(volts))/2
    armed=False
    hits=[]
    for j,v in enumerate(volts):
        if v < mid-.05*vpp: armed=True
        if armed and v>=mid: hits.append(j); armed=False
    if len(hits)<2: raise ValueError(f'{path.name} has too few cycles')
    freq=(len(hits)-1)*100000/(hits[-1]-hits[0])
    target=int(path.stem.split('-')[-1])
    if abs(freq-target)>target*.04:
        raise ValueError(f'{path.name} appears to be {freq:.1f} Hz. Check frequency')
    return vpp

def report(folder,revision,resistance=6000.,cap_nf=100.):
    if not all(math.isfinite(v) and v>0 for v in (resistance,cap_nf)):
        raise ValueError('Use positive, finite R and C')
    cutoff=1/(2*math.pi*resistance*cap_nf*1e-9)
    def ideal(f): return 1/math.hypot(1,f/cutoff)
    files=[folder/'raw'/f'{kind}-{f}.csv' for f in FREQUENCIES for kind in ('base','filter')]
    missing=[p.name for p in files if not p.exists()]
    if missing: raise ValueError('Missing raw files: '+', '.join(missing))
    lines=['# RC sweep','',f'Firmware `{revision}` · R = {resistance:g} Ω · C = {cap_nf:g} nF · predicted cutoff {cutoff:.1f} Hz','',
           'The curve compares peak-to-peak ratios from submitted CSVs with the nominal first-order response. Check provenance and repeatability in the build log.','',
           '![Filter response](response.png)','',
           '| Hz | Baseline Vpp | Filtered Vpp | CSV gain | Model gain |',
           '|---:|---:|---:|---:|---:|']
    gains=[]
    for f in FREQUENCIES:
        a,b=[amplitude(folder/'raw'/f'{kind}-{f}.csv') for kind in ('base','filter')]
        gains.append(b/a)
        lines.append(f'| {f} | [{a:.4f}](raw/base-{f}.csv) | [{b:.4f}](raw/filter-{f}.csv) | {b/a:.4f} | {ideal(f):.4f} |')
    xs=[10**(1.9+1.5*i/200) for i in range(201)]
    fig,ax=plt.subplots(figsize=(8,4.3),layout='constrained')
    ax.semilogx(xs,[ideal(f) for f in xs],label='RC model',c='#166273')
    ax.scatter(FREQUENCIES,gains,label='CSV ratios',c='#d3531d',zorder=3)
    ax.axvline(cutoff,ls=':',color='#688299',label=f'Predicted cutoff {cutoff:.1f} Hz')
    ax.set(xlabel='Frequency (Hz)',ylabel='Amplitude ratio (V/V)',ylim=(0,max(1.05,max(gains)*1.08)))
    ax.set_xticks(FREQUENCIES,[str(f) for f in FREQUENCIES])
    ax.grid(alpha=.2);ax.legend()
    fig.savefig(folder/'response.png',dpi=150)
    plt.close(fig)
    (folder/'report.md').write_text('\n'.join(lines)+'\n',encoding='utf8')
    return gains

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--revision',required=True,help='Short Git hash of tested firmware')
    ap.add_argument('--ohms',type=float,default=6000.)
    ap.add_argument('--nf',type=float,default=100.)
    args=ap.parse_args()
    try: report(BASE,args.revision,args.ohms,args.nf)
    except (ValueError,KeyError,OSError) as exc: ap.error(str(exc))
    print('Created measurements/report.md and response.png. Review both before committing.')
