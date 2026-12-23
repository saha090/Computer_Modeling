"""Extract the Delaunay stars and Voronoi cells of the nearest sites."""
from pathlib import Path
from itertools import combinations
import csv

data = Path(__file__).resolve().parent/'data'
def records(ext):
    with (data/('stars.1.'+ext)).open() as f:
        n=int(next(f).split()[0])
        for i in range(1,n+1):
            row=next(f).split()
            assert int(row[0])==i
            yield row

sizes=(1,5,20,50)
limit=max(sizes)
cells={}
for row in records('v.cell'):
    i,n,*faces=map(int,row)
    assert len(faces)==n
    cells[i]=set(faces)
    if i==limit: break
wanted=set.union(*cells.values())
facets={}
for row in records('v.face'):
    i=int(row[0])
    if i in wanted:
        a,b,n,*edges=map(int,row[1:])
        assert len(edges)==n and min(a,b)<=limit
        facets[i]=set(edges)
wanted=set.union(*facets.values())
edges={}
for row in records('v.edge'):
    i=int(row[0])
    if i in wanted:
        a,b=map(int,row[1:3])
        assert min(a,b)>0
        edges[i]=(a,b)
wanted=set(v for pair in edges.values() for v in pair)
centers={int(r[0]):r[1:4] for r in records('v.node') if int(r[0]) in wanted}
tets={int(r[0]):tuple(map(int,r[1:5])) for r in records('ele') if int(r[0]) in wanted}
sites=set(v for tet in tets.values() for v in tet)
stars={int(r[0]):r[1:4] for r in records('node') if int(r[0]) in sites}
with (data/'stars.csv').open(encoding='utf8') as f:
    spectral={i:(r['spect'] or '?')[0] for i,r in enumerate(csv.DictReader(f),1) if i in sites}
with (data/'local_tetrahedra.csv').open('w',newline='') as f:
    writer=csv.writer(f)
    writer.writerow(['tet','node1','node2','node3','node4','cx','cy','cz'])
    for i,t in tets.items(): writer.writerow([i,*t,*centers[i]])
for size in sizes:
    fs=set.union(*(cells[i] for i in range(1,size+1)))
    es=set.union(*(facets[i] for i in fs))
    vs={v for e in es for v in edges[e]}
    assert vs=={k for k,t in tets.items() if min(t)<=size}
    ds={pair for v in vs for pair in combinations(sorted(tets[v]),2)}
    ns={v for pair in ds for v in pair}
    assert len(vs)-len(es)+len(fs)==size+1
    print(size,len(ns),len(ds),len(vs),len(es),len(fs))
    with (data/f'view{size}.txt').open('w') as f:
        print(len(ns),len(ds),len(vs),len(es),len(fs),file=f)
        for i in sorted(ns): print(i,*stars[i],spectral[i],file=f)
        for a,b in sorted(ds): print(*stars[a],*stars[b],file=f)
        for e in sorted(es):
            a,b=edges[e]
            print(*centers[a],*centers[b],file=f)

