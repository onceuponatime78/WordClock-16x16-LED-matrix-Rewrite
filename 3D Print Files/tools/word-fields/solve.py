# Places the words of vocab.py in the 16 x 16 grid (constraint solver), result in data/
# Usage: solve.py <de|es|fr|it|nl|sv|pl> <horizon|spread|full|office> <seconds> <threads>
# horizon = Bottom Half Clock. Run spread first: full and office start from its result
# A result that exists already is never replaced: those fronts are printed. To change words, use adapt.py
import os,sys,json
from ortools.sat.python import cp_model
sys.path.insert(0,sys.path[0]); from vocab import V,ONE
lang,kind,limit=sys.argv[1],sys.argv[2],float(sys.argv[3])   # kind: spread | horizon
if os.path.exists(sys.path[0]+f'/data/{lang}_{kind}.json'): raise SystemExit(f'{lang} {kind} is fixed. Use adapt.py for other words')
v=V[lang]; part=v['part']; txt=lambda w:w.split('_')[0]
W=16;R=15
m=cp_model.CpModel()
sents=[]
for h in range(13):
    for s in v['steps']:
        o=v['hours'][h]; seq=v['always'].split()
        for t in s.split(): seq+= o.split() if t in '*+' else [t]
        sents.append(seq)
    sents.append(v['always'].split()+v['hours'][12].split())
if v['one']: sents.append(v['always'].split()+[v['one'],'UHR'])
time=sorted({w for s in sents for w in s})
for a in list(time):
    if a in part and part[a][0] not in time: raise SystemExit('Teil '+a)
fix=json.load(open(sys.path[0]+f'/data/{lang}_spread.json')) if kind in('full','office') else None
grids=['full','office'] if kind=='spread' else [kind] if fix else ['full']
X={}  # (grid,word)->dict
L={g:[[{} for _ in range(W)] for _ in range(R)] for g in grids}
def letter(g,r,c,ch):
    d=L[g][r][c]
    if ch not in d: d[ch]=m.new_bool_var('')
    return d[ch]
class Word: pass
def new(w,gs,opt):
    o=Word();o.t=txt(w);o.n=len(o.t);o.x={(r,c):m.new_bool_var('') for r in range(R) for c in range(W-o.n+1)}
    o.on=m.new_bool_var('') if opt else 1
    m.add(sum(o.x.values())==o.on)
    o.pos=m.new_int_var(0,R*17,'');m.add(o.pos==sum((r*17+c)*b for (r,c),b in o.x.items()))
    o.row=m.new_int_var(0,R,'');m.add(o.row==sum(r*b for (r,c),b in o.x.items()))
    for (r,c),b in o.x.items():
        for g in gs:
            for i,ch in enumerate(o.t): m.add_implication(b,letter(g,r,c+i,ch))
    return o
class Part:
    def __init__(s,p,off,t): s.pos=p.pos+off;s.n=len(t);s.on=p.on;s.t=t;s.p=p
def build(words,gs,opt):
    d={w:new(w,gs,opt) for w in words if w not in part}
    for w in words:
        if w in part: d[w]=Part(d[part[w][0]],part[w][1],txt(w))
    return d
T=build(time,grids,False)
def before(a,b,cond=None):
    c=m.add(a.pos+a.n+1<=b.pos)
    if cond is not None: c.only_enforce_if(cond)
if fix:
    for w,o in T.items():
        if not isinstance(o,Part): r,c=fix[kind]['time'][w];m.add(o.x[r,c]==1)
done=set()
for s in sents:
    for a,b in zip(s,s[1:]):
        if (a,b) not in done: done.add((a,b));before(T[a],T[b])
info={};use={};score=[]
def phrase_words(p):
    return p.rstrip('*°').split()
for g in grids:
    ps=v[g]; need=[v['wifi']]+([v['today'],v['tomorrow'],v['temp']] if g=='full' else [])
    ws=set(need)
    for p in ps:
        for w in phrase_words(p): ws|=({'LADY','BOSS'} if w=='@' else {w})
    ws|={part[w][0] for w in list(ws) if w in part}
    I=build(sorted(ws),[g],True); info[g]=I
    if 'BOSS' in I: before(I['LADY'],I['BOSS'],[I['LADY'].on])
    for w in need: m.add(I[w].on==1)
    for i,p in enumerate(ps):
        u=m.new_bool_var('');use[g,p]=u;score.append((60-i if i<16 else 30)*u)
        q=phrase_words(p)
        for w in q:
            for z in (['LADY','BOSS'] if w=='@' else [w]): m.add_implication(u,I[z].on)
        for a,b in zip(q,q[1:]):
            for y in (['LADY','BOSS'] if a=='@' else [a]):
                for z in (['LADY','BOSS'] if b=='@' else [b]): before(I[y],I[z],[u])
        if p[-1] in '*°':
            for d in (v['today'],v['tomorrow']): before(I[d],I[q[0]],[u])
    # Lücke zwischen Uhrzeit und Infowort
    for r in range(R):
        for c in range(W):
            tc=m.new_bool_var('')
            for o in T.values():
                if isinstance(o,Part): continue
                for (rr,cc),b in o.x.items():
                    if rr==r and cc-1<=c<=cc+o.n: m.add_implication(b,tc)
            cov=[b for o in I.values() if not isinstance(o,Part) for (rr,cc),b in o.x.items() if rr==r and cc<=c<cc+o.n]
            if g=='full':
                m.add(sum(cov)+tc<=1)
                m.add(sum(b for o in I.values() if not isinstance(o,Part) for (rr,cc),b in o.x.items() if rr==r and cc<=c<=cc+o.n)<=1)
            else:
                for b in cov: m.add_implication(b,~tc)
for g in grids:
    for row in L[g]:
        for d in row: m.add_at_most_one(d.values())
real=[o for o in T.values() if not isinstance(o,Part)]
if kind=='horizon':
    h=m.new_int_var(4,12,'')
    for o in real: m.add(o.row>=h)
    for o in info['full'].values():
        if not isinstance(o,Part): m.add(o.row<h)
else:
    for r in range(R): m.add(sum(b for o in real for (rr,c),b in o.x.items() if rr==r)>=1)
for g in grids: m.add(sum(use[g,p] for p in v[g])<=16)
for g in grids:
    for p in v[g]:
        if p[-1] in '*°': m.add(use[g,p]==1)
    if lang=='pl' and g=='office': m.add_bool_or([use[g,'NIE PRZESZKADZAĆ'],use[g,'NIE PUKAĆ']])
    for q in ONE:
        q=[use[g,p] for p in q if (g,p) in use]
        if len(q)>1: m.add_at_most_one(q)
if kind in('full','spread'): m.add(info['full'][v['temp']].row<=7)
m.maximize(sum(score))
s=cp_model.CpSolver();s.parameters.max_time_in_seconds=limit;s.parameters.num_workers=int(sys.argv[4])
st=s.solve(m)
print(lang,kind,s.status_name(st),s.objective_value if st in(2,4) else '',s.best_objective_bound,round(s.wall_time))
if st in (2,4):
    out={}
    for g in grids:
        def rc(o):
            p=s.value(o.pos);return [p//17,p%17]
        out[g]=dict(time={w:rc(o) for w,o in T.items()},info={w:rc(o) for w,o in info[g].items() if s.value(o.on)},phrases=[p for p in v[g] if s.value(use[g,p])])
        print(' fehlt',g,[p for p in v[g] if not s.value(use[g,p])])
        a=[['.']*16 for _ in range(15)]
        for k in('time','info'):
            for w,(r,c) in out[g][k].items():
                for i,ch in enumerate(txt(w)): a[r][c+i]=ch
        print('\n'.join('  '+''.join(x) for x in a))
    json.dump(out,open(sys.path[0]+f'/data/{lang}_{kind}.json','w'),ensure_ascii=False)
