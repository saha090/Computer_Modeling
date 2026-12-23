"""Build the display cache and SQLite tables from HYG with TetGen 1.5."""
import csv
import math
import sqlite3
import struct
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent
DATA = ROOT / 'data'
LIMIT = 500
CLASSES = 'OBAFGKM'


def section(p, neighbors, axis, side):
    # Intersect a square with the half-planes of closer points to p than q.
    u, v = (axis+1)%3, (axis+2)%3
    h = LIMIT
    poly = [(-h,-h), (h,-h), (h,h), (-h,h)]
    for q in neighbors:
        a, b = q[u]-p[u], q[v]-p[v]
        c = (a*(p[u]+q[u])+b*(p[v]+q[v]) +
             (q[axis]-p[axis])*(q[axis]+p[axis]-2*side))/2
        old, poly = poly, []
        x, y = old[-1]
        d = a*x+b*y-c
        for X, Y in old:
            D = a*X+b*Y-c
            if (D>0) != (d>0):
                t = d/(d-D)
                poly.append((x+t*(X-x), y+t*(Y-y)))
            if D<=0:
                poly.append((X,Y))
            x,y,d = X,Y,D
        if not poly:
            return [], 0
    area = sum(x*Y-y*X for (x,y),(X,Y) in zip(poly,poly[1:]+poly[:1]))/2
    return [((side,x,y)[-axis:]+(side,x,y)[:-axis]) for x,y in poly], area


def clip(p, direction, end):
    start = 0.
    for x,d in zip(p,direction):
        if not d:
            if abs(x)>LIMIT:
                return []
            continue
        a,b = (-LIMIT-x)/d, (LIMIT-x)/d
        start, end = max(start,min(a,b)), min(end,max(a,b))
        if start>=end:
            return []
    return [tuple(x+t*d for x,d in zip(p,direction)) for t in (start,end)]


def rows(folder, suffix):
    with (folder/('stars.1.'+suffix)).open() as f:
        n = int(next(f).split()[0])
        for i in range(1,n+1):
            row = next(f).split()
            assert int(row[0])==i
            yield row


def database(folder, name, tables):
    with sqlite3.connect(DATA/(name+'.sqlite')) as db:
        for ext, cols in tables.items():
            table = ext.replace('.','_')
            db.execute('DROP TABLE IF EXISTS '+table)
            fields = cols.split()
            db.execute('CREATE TABLE '+table+' (id INTEGER PRIMARY KEY,'+
                       ','.join(k+(' TEXT' if k=='links' else ' REAL' if k in ('x','y','z','dx','dy','dz') else ' INTEGER') for k in fields)+')')
            n = len(fields)+1
            def values():
                for r in rows(folder, ext):
                    if fields[-1]=='links':
                        yield r[:n-1]+[' '.join(r[n-1:])]
                    else:
                        yield r[:n]+[None]*max(0,n-len(r))
            db.executemany('INSERT INTO '+table+' VALUES ('+','.join(['?']*n)+')', values())
    db.close()


def build(key, points, folder, exe):
    with (folder/'stars.node').open('w') as f:
        print(len(points),3,0,0,file=f)
        for i,p in enumerate(points,1):
            print(i,*p,file=f)
    subprocess.run([exe,'-Qfenv','stars.node'],cwd=folder,check=True)
    database(folder,key+'_DT',{'node':'x y z','edge':'a b marker','face':'a b c marker',
                               'ele':'a b c d','neigh':'a b c d'})
    database(folder,key+'_VD',{'v.node':'x y z','v.edge':'a b dx dy dz',
                               'v.face':'a b n links','v.cell':'n links'})
    neighbors = [[] for p in points]
    dt, vd = [], []
    for _,a,b,*_ in rows(folder,'edge'):
        i,j = int(a)-1,int(b)-1
        neighbors[i].append(points[j])
        neighbors[j].append(points[i])
        dt.extend((points[i],points[j]))
    centers = [tuple(map(float,r[1:4])) for r in rows(folder,'v.node')]
    # TetGen 1.5 may supply an inward normal. Orient each hull ray
    # away from the fourth vertex, using the dual face and tetrahedron.
    tetra = [set(map(int,r[1:5])) for r in rows(folder,'ele')]
    for edge,face in zip(rows(folder,'v.edge'),rows(folder,'face'),strict=True):
        idx,a,b = map(int,edge[:3])
        tri = set(map(int,face[1:4]))
        assert idx==int(face[0]) and tri < tetra[a-1]
        p = centers[a-1]
        if b==-1:
            x,y,z = [points[i-1] for i in sorted(tri)]
            other = points[next(iter(tetra[a-1]-tri))-1]
            u = [j-i for i,j in zip(x,y)]
            v = [j-i for i,j in zip(x,z)]
            d = tuple(u[i-2]*v[i-1]-u[i-1]*v[i-2] for i in range(3))
            if sum(t*(j-i) for t,i,j in zip(d,x,other))>0:
                d = tuple(-t for t in d)
            vd.extend(clip(p,d,math.inf))
        else:
            assert tri < tetra[b-1]
            q = centers[b-1]
            vd.extend(clip(p,tuple(y-x for x,y in zip(p,q)),1.))
    groups = [points,dt,vd]
    counts = []
    for axis in range(3):
        for side in (-LIMIT,LIMIT):
            lines,area,count = [],0.,0
            for p,adj in zip(points,neighbors):
                poly,s = section(p,adj,axis,side)
                if s>1e-9:
                    area += s
                    count += 1
                    for a,b in zip(poly,poly[1:]+poly[:1]):
                        lines.extend((a,b))
            assert abs(area-4*LIMIT**2)<1e-4, (key,axis,side,area)
            vertices = set(lines)
            for pt in set(vd):
                if abs(pt[axis]-side)<1e-7:
                    assert min(math.dist(pt,v) for v in vertices)<0.001, (key,pt)
            counts.append(count)
            groups.append(lines)
    print(key,len(points),len(dt)//2,len(vd)//2,counts,flush=True)
    with (DATA/(key+'.bin')).open('wb') as f:
        f.write(struct.pack('<6i',*counts))
        for group in groups:
            f.write(struct.pack('<i',len(group)))
            for p in group:
                assert all(abs(x)<=LIMIT+1e-6 for x in p)
                f.write(struct.pack('<3f',*p))


def main():
    DATA.mkdir(exist_ok=True)
    exe = ROOT/'tetgen.exe'
    if not exe.exists():
        exe = ROOT.parent/'Lab3/tetgen.exe'
    catalog = {k:{} for k in CLASSES}
    total = selected = 0
    with (ROOT.parent/'Lab2/data/Stars.csv').open(encoding='utf-8-sig',newline='') as f:
        for row in csv.DictReader(f):
            if not row['dist'] or float(row['dist'])*3.262>LIMIT:
                continue
            total += 1
            k = row['spect'][:1].upper()
            if k in catalog:
                selected += 1
                p = tuple(float(row[c])*3.262 for c in 'xyz')
                catalog[k].setdefault(p,row['id'])
    print('Within radius, classified:',total,selected,flush=True)
    with tempfile.TemporaryDirectory() as tmp:
        for k in CLASSES:
            build(k,list(catalog[k]),Path(tmp),exe)


if __name__=='__main__':
    main()
