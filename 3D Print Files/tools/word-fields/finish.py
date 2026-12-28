# Sets the filler letters and makes the grid and the firmware entry of a word field. Prints them all
import sys,json,random,re
sys.path[:0]=[sys.path[0],sys.path[0]+'/..']; from vocab import V; import firmware_plates
D=sys.path[0]+'/data/'; ABC='ABCDEFGHIJKLMNOPQRSTUVWXYZ'
BAD='SEXE NAZI SS HURE FUCK FICK PUTA MIERDA CAZZO MERDE MERDA KURWA CHUJ KUT LUL FITTA KUK ANUS ARSCH PORN PIPI PIS KKK HH TOD MORD KRIEG SHIT GAY FAG CON CUL PUTE GEIL ISIS IRA RAF'.split()
def txt(w): return w.split('_')[0]
def grid(lang,kind):
    v=V[lang]; j=json.load(open(D+f'{lang}_{"horizon" if kind=="horizon" else "spread"}.json')); d=j['office' if kind=='office' else 'full']
    try: d2=json.load(open(D+f'{lang}_{kind}.json'))[kind] if kind!='horizon' else None
    except FileNotFoundError: d2=None
    if d2: d=d2
    d['phrases']=[p for p in v['office' if kind=='office' else 'full'] if p in d['phrases']][:16]
    keep={v['wifi']}|(set() if kind=='office' else {v['today'],v['tomorrow'],v['temp']})
    for p in d['phrases']:
        for w in p.rstrip('*°').split(): keep|={'LADY','BOSS'} if w=='@' else {w}
    keep|={v['part'][w][0] for w in list(keep) if w in v['part']}
    d['info']={w:x for w,x in d['info'].items() if w in keep}
    g=[[None]*16 for _ in range(16)]
    for k in('time','info'):
        for w,(r,c) in d[k].items():
            for i,ch in enumerate(txt(w)): assert g[r][c+i] in(None,ch); g[r][c+i]=ch
    last='+1234'; mi=v['minute'][1]
    for i,ch in enumerate(last): g[15][i]=ch
    at=6 if 6+len(mi)<=16 else 5
    for i,ch in enumerate(mi): g[15][at+i]=ch
    free=[(r,c) for r in range(16) for c in range(16) if g[r][c] is None]
    base=set(ch for r in g for ch in r if ch)
    need=[c for c in ABC if c not in base]; vocab={txt(w) for w in list(d['time'])+[w for p in v['full']+v['office'] for w in p.rstrip('*°').split()] if len(txt(w))>1}
    count=lambda G:sum(l.count(w) for l in G for w in vocab)
    raw=count([''.join(x or '.' for x in r) for r in g]); rnd=random.Random(5); best=None
    for t in range(4000):
        a=[r[:] for r in g]; cells=free[:]; rnd.shuffle(cells); todo=need[:]; rnd.shuffle(todo)
        for r,c in cells:
            nb={a[y][x] for y in(r-1,r,r+1) for x in(c-1,c,c+1) if 0<=y<16 and 0<=x<16}
            ch=todo.pop() if todo else rnd.choice([x for x in 'BCFGHJKLMPQVWXYZD' if x not in nb] or ['X']); a[r][c]=ch
        A=[''.join(r) for r in a]; lines=A+[''.join(r[c] for r in A) for c in range(16)]
        fr=set(free)
        bad=0
        for n,l in enumerate(lines):
            for b in BAD:
                for m in re.finditer(b,l):
                    cs=[(n,x) if n<16 else (x,n-16) for x in range(m.start(),m.end())]
                    bad+=any(q in fr for q in cs)
        k=(len(todo),count(A)-raw,bad,sum(A[r][c] in 'STNER' for r,c in free))
        if best is None or k<best[0]: best=(k,A)
        if k[:3]==(len(need)-min(len(need),len(free)),0,0) and t>300: break
    return best[1],d,best[0],len(free)
def spec(A,w,pos): return firmware_plates.spec(A,txt(w),pos)
def entry(lang,kind):
    v=V[lang]; A,d,k,n=grid(lang,kind); t=lambda w:spec(A,w,d['time'][w]); i=lambda w:spec(A,w,d['info'][w])
    sent=lambda s:' '.join(x if x in '*+' else t(x) for x in s.split())
    ph=[p for p in v['office' if kind=='office' else 'full'] if p in d['phrases']][:16]
    ex=[]
    for p in ph:
        ws=p.rstrip('*°').split(); name=p.rstrip('*°').replace('@','BOSS').replace('_o','')
        ex.append((name,' '.join(i(w) for w in ws if w!='@'),p[-1]=='*','@' in ws))
    fam={'horizon':('2026','Bottom Half Clock'),'full':('2026full','Full Front'),'office':('2026office','Office')}[kind]
    o=kind=='office'
    p=dict(id=lang+fam[0],name=f'{fam[1]} {v["name"]}',rows=A,always=sent(v['always']),hours=[sent(h) for h in v['hours']],one=t(v['one']) if v['one'] else None,
        steps=[sent(x) for x in v['steps']],minutes=[f'16:+ 16:{x} 16:'+v['minute'][x>1] for x in range(1,5)],wifi=i(v['wifi']),extra=ex,
        today=None if o else i(v['today']),tomorrow=None if o else i(v['tomorrow']),single=o,boss=[i('BOSS'),i('LADY'),i('LADY')+' '+i('BOSS')] if o else [])
    return A,firmware_plates.cpp(p),ph,k,n
if __name__=='__main__':
    for l in sys.argv[1:] or V:
        for k in('horizon','full','office'):
            try: A,s,ph,b,n=entry(l,k)
            except FileNotFoundError: continue
            miss=[p for p in V[l]['office' if k=='office' else 'full'] if p not in ph]
            print(l,k,len(ph),'Sprüche, fehlt',miss,'frei',n,'Güte',b); print('\n'.join('   '+r for r in A))
