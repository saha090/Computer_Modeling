"""Prepare the six-column HYG catalogue and matching one-based TetGen nodes."""
import csv
from pathlib import Path
from math import isfinite
import sys
import subprocess

root = Path(__file__).resolve().parent
data = root / 'data'
data.mkdir(exist_ok=True)
source = Path(sys.argv[1]) if len(sys.argv)>1 else root.parent / 'Lab2/data/Stars.csv'
systems = {}
missing = 0
with source.open(encoding='utf-8-sig', newline='') as f:
    for total, row in enumerate(csv.DictReader(f),1):
        if not row['dist'] or not all(row[k] and isfinite(float(row[k])) for k in 'xyz'):
            missing += 1
            continue
        key = row['comp_primary'] or row['id']
        if key not in systems or row['id']==key:
            systems[key] = row
unique = {}
for r in systems.values():
    pos = tuple(float(r[k]) for k in 'xyz')
    unique.setdefault(pos, r)
rows = sorted(unique.values(), key=lambda r:sum(float(r[k])**2 for k in 'xyz'))
print('Total, missing distance/XYZ, merged components, duplicate XYZ, nodes:',
      total,missing,total-missing-len(systems),len(systems)-len(rows),len(rows),flush=True)
with (data/'stars.csv').open('w',encoding='utf8',newline='') as f, (data/'stars.node').open('w') as nodes:
    writer = csv.DictWriter(f,'id proper x y z spect'.split(),extrasaction='ignore')
    writer.writeheader()
    print(len(rows),3,0,0,file=nodes)
    for i,r in enumerate(rows,1):
        writer.writerow(r)
        print(i,r['x'],r['y'],r['z'],file=nodes)
subprocess.run([str(root/'tetgen.exe'),'-fenv','stars.node'],cwd=data,check=True)
