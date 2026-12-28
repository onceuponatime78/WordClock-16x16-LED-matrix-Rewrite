# Makes a new front plate from an existing one: other phrases, everything else stays where it is as far as possible.
# Usage: adapt.py <plate> "OLD PHRASE=NEW PHRASE" "OLD PHRASE=" "=NEW PHRASE" ... [--write]
#   adapt.py en2026 "MAIL=POST"            shows the result
#   adapt.py en2026 "MAIL=POST" --write    adds it to the firmware as en2026-2; en2026 stays as it is
# The words of the time never move, so every sentence of the time stays. Of all solutions it takes the one that moves the
# fewest words, then the one that changes the fewest letters. The same input gives the same result.
import random,re,sys
sys.path[:0]=[sys.path[0],sys.path[0]+'/..']
from ortools.sat.python import cp_model
from finish import ABC,BAD
from firmware_plates import *
from letters import shapes
W=16; LIMIT=10

def read(p):
    # positions of the words of a plate: {word: (row, column)} for time and phrases, and the phrases as lists of words
    at=lambda s:[(x,r,c) for x,r,c in (place(p['rows'],w) for w in (s or '').split() if w not in '*+')]
    time={w for s in [p['always'],*p['hours'],p['one'],*p['steps'],*p['minutes']] for w in at(s)}
    info={}
    for s in [p['wifi'],p['today'],p['tomorrow'],*[e[1] for e in p['extra']],*(p['boss'] or [])]:
        for x,r,c in at(s): assert info.setdefault(x,(r,c))==(r,c),f'{x} is there twice'
    return time,info

def change(p,wishes):
    # new list of phrases: (name, dated, boss)
    ex=[(n,d,b) for n,_,d,b in p['extra']]; names=[e[0] for e in ex]
    for w in wishes:
        if w.count('=')!=1: sys.exit(f'"{w}": write "OLD PHRASE=NEW PHRASE", "OLD PHRASE=" or "=NEW PHRASE"')
        old,new=(' '.join(x.upper().split()) for x in w.split('='))
        if old and old not in names: sys.exit(f'{p["id"]} has no phrase "{old}". It has: '+', '.join(names))
        if new in [n for n in names if n!=old]: sys.exit(f'{p["id"]} already has "{new}"')
        i=names.index(old) if old else len(ex)
        ex[i:i+1]=[(new,ex[i][1] if old else False,bool(p['single']) and 'BOSS' in new.split())] if new else []
        names=[e[0] for e in ex]
    if len(ex)>16: sys.exit(f'{len(ex)} phrases, but a plate has at most 16. Remove one with "PHRASE="')
    return ex

def solve(p,ex,time,info):
    # -> {word: (row, column)}
    half='full' not in p['id'] and 'office' not in p['id']; one=bool(p['single']); rows=p['rows']
    fixed=[re.sub(r'^\d+:|#\d+$','',w) for w in ' '.join(x or '' for x in (p['wifi'],p['today'],p['tomorrow'])).split()]
    today=[re.sub(r'^\d+:|#\d+$','',x) for x in (p['today'],p['tomorrow']) if x]
    boss=['LADY','BOSS'] if one else []
    words=list(dict.fromkeys(fixed+boss+[w for n,_,_ in ex for w in n.split()]))
    if long:=[w for w in words if len(w)>W]: sys.exit(f'Longer than {W} letters: '+' '.join(long))
    taken={(r,c+i) for x,r,c in time for i in range(len(x))}; near=taken|{(r,c+d) for r,c in taken for d in(-1,1)}
    last=min(r for r,c in taken) if half else 15
    m=cp_model.CpModel(); X={}; letter={}; cost=[]; moved=[]
    inside={}   # GUTE within GUTEN: moves along
    if not one:
        for a in words:
            for b in words:
                if a!=b and a in info and b in info and a in b and b not in inside and info[a][0]==info[b][0] and 0<=info[a][1]-info[b][1]<=len(b)-len(a): inside[a]=(b,info[a][1]-info[b][1])
    temp=[w for w in words if re.match('TEMP[EÉ]RATU',w)]
    for w in words:
        if w in inside: continue
        n=len(w); X[w]={(r,c):m.new_bool_var('') for r in range(last) for c in range(W-n+1) if not any((r,c+i) in near for i in range(n)) and (w not in temp or r<=max(7,info.get(w,(0,))[0]))}
        m.add_exactly_one(X[w].values())
        for (r,c),b in X[w].items():
            for i,ch in enumerate(w): m.add_implication(b,letter.setdefault((r,c+i),{}).setdefault(ch,m.new_bool_var('')))
            if info.get(w)!=(r,c): cost.append((1000*sum(rows[r][c+i]!=ch for i,ch in enumerate(w))+r*W+c)*b)
        if w in info: moved.append(1-X[w][info[w]])
    for d in letter.values(): m.add_at_most_one(d.values())
    if not one:   # several phrases can light up at once: no shared letters and a gap, except where there never was one
        touch={(a,b) for a in X for b in X if a in info and b in info and info[b]==(info[a][0],info[a][1]+len(a))}
        for r in range(last):
            for c in range(W): m.add(sum(b for w in X for (y,x),b in X[w].items() if y==r and x<=c<=x+len(w) and not(c==x+len(w) and info.get(w)==(y,x) and any(a==w for a,_ in touch)))<=1)
        for a,b in touch: m.add(X[a][info[a]]+sum(v for w in X if w!=b for q,v in X[w].items() if q==info[b])<=1)
    def pos(w):
        o=0
        if w in inside: w,o=inside[w]
        return sum((r*17+c)*b for (r,c),b in X[w].items())+o
    done=set()
    def before(a,b):
        if (a,b) not in done: done.add((a,b)); m.add(pos(a)+len(a)+1<=pos(b))
    if one: before('LADY','BOSS')
    for name,dated,b in ex:
        q=name.split(); alt=lambda w:boss if b and w=='BOSS' else [w]
        for x,y in zip(q,q[1:]):
            for i in alt(x):
                for j in alt(y): before(i,j)
        if today and (dated or q[0] in temp):
            for d in today: before(d,q[0])
    # first without moving a word, then with one, two, ... The limit counts the work of the solver, not seconds, so it is the same on every computer
    m.minimize(sum(cost)); moves=m.new_int_var(0,len(moved),''); m.add(sum(moved)==moves)
    for k in [*range(min(len(moved),8)),len(moved)]:
        n=m.clone(); n.add(n.get_int_var_from_proto_index(moves.index)<=k)
        s=cp_model.CpSolver(); s.parameters.num_workers=1; s.parameters.random_seed=1; s.parameters.max_deterministic_time=LIMIT
        st=s.solve(n)
        if st in(cp_model.OPTIMAL,cp_model.FEASIBLE): break
    else: sys.exit('No place found for these words. Take shorter words or remove a phrase' if st!=cp_model.INFEASIBLE else 'This does not fit on the plate. Take shorter words or remove a phrase')
    out={w:next(k for k,b in x.items() if s.value(b)) for w,x in X.items()}
    for w,(b,o) in inside.items(): out[w]=(out[b][0],out[b][1]+o)
    return out

def cells(time,info): return {(r,c+i):ch for x,r,c in [*time,*((w,*q) for w,q in info.items())] for i,ch in enumerate(x)}
def lines(a): return [''.join(r) for r in a]+[''.join(r[c] for r in a) for c in range(W)]
def hits(ls,words): return {(n,h.start(),w) for n,l in enumerate(ls) for w in words for h in re.finditer(f'(?={re.escape(w)})',l)}

def fill(rows,time,old,new):
    # filler letters stay, cells that became free get new ones; others change only if a letter of the alphabet would be missing
    # or an unwanted word would appear
    was,now=cells(time,old),cells(time,new); free=[(r,c) for r in range(W) for c in range(W) if (r,c) not in now]
    vacated=[q for q in free if q in was]; keep=[q for q in free if q not in was]
    vocab={x for x in [*new,*(t[0] for t in time)] if len(x)>1}
    bare=lines([[now.get((r,c),'.') for c in range(W)] for r in range(W)])
    fine=hits(bare,vocab)|hits(bare,BAD)|hits(lines(rows),vocab)|hits(lines(rows),BAD); rnd=random.Random(5); best=None
    for extra in range(min(len(keep),6)+1):
        for _ in range(400):
            swap=rnd.sample(keep,extra); todo=vacated+swap; rnd.shuffle(todo)
            a=[[now.get((r,c),'' if (r,c) in todo else rows[r][c]) for c in range(W)] for r in range(W)]
            need=[x for x in ABC if not any(x in r for r in a)]; rnd.shuffle(need)
            for r,c in todo:
                nb={a[y][x] for y in(r-1,r,r+1) for x in(c-1,c,c+1) if 0<=y<W and 0<=x<W}
                a[r][c]=need.pop() if need else rnd.choice([x for x in 'BCFGHJKLMPQVWXYZD' if x not in nb] or ['X'])
            k=len(need)+len((hits(lines(a),vocab)|hits(lines(a),BAD))-fine)
            if best is None or k<best[0]: best=(k,[''.join(r) for r in a],need)
            if not k: return best[1:]
            if not todo: break
    return best[1:]

def adapt(p,wishes):
    # -> new plate (without number), old and new positions of the phrases, letters that are missing now
    ex=change(p,wishes); time,old=read(p)
    if wrong:=sorted({c for n,_,_ in ex for c in n}-set(shapes())-{' '}): sys.exit('No letter shape in the design for: '+' '.join(wrong))
    new=solve(p,ex,time,old); rows,missing=fill(p['rows'],time,old,new)
    def again(s):   # the same words, counted anew if letters occur twice in a row
        return None if s is None else ' '.join(w if w in '*+' else spec(rows,x,new[x] if x in new and (r,c)==old[x] and (x,r,c) not in time else (r,c)) for w in s.split() for x,r,c in [place(p['rows'],w) if w not in '*+' else (0,0,0)])
    n=dict(p,rows=rows)
    for k in('always','one','wifi','today','tomorrow'): n[k]=again(p[k])
    for k in('hours','steps','minutes','boss'): n[k]=p[k] and [again(x) for x in p[k]]
    n['extra']=[(name,' '.join(spec(rows,w,new[w]) for w in name.split() if not(b and w=='BOSS')),d,b) for name,d,b in ex]
    return n,old,new,missing

if __name__=='__main__':
    a=[x for x in sys.argv[1:] if x!='--write']; D=read_plates()
    if len(a)<2 or a[0] not in D or '2026' not in a[0]: sys.exit('Usage: adapt.py <plate> "OLD PHRASE=NEW PHRASE" ... [--write]. Plates: '+' '.join(k for k in D if '2026' in k))
    p=D[a[0]]; n,old,new,missing=adapt(p,a[1:]); root=re.sub(r'-\d+$','',p['id']); k=2
    while f'{root}-{k}' in D: k+=1
    n['id']=f'{root}-{k}'; n['name']=f'{D[root]["name"]} {k}'
    print(f'{p["id"]:22}{n["id"]:22}changed'); same=0
    for x,y in zip(p['rows'],n['rows']): print(f'{x:22}{y:22}'+''.join('.' if i==j else j for i,j in zip(x,y))); same+=sum(i==j for i,j in zip(x,y))
    at=lambda q:f'row {q[0]+1}, column {q[1]+1}'
    for w in sorted(new,key=new.get):
        if w not in old: print('new     ',w,'in',at(new[w]))
        elif new[w]!=old[w]: print('moved   ',w,'from',at(old[w]),'to',at(new[w]))
    for w in old:
        if w not in new: print('removed ',w)
    print(f'{same} of 256 letters stay, the words of the time all stay'+(f'. Not on the plate any more: {" ".join(missing)}' if missing else ''))
    if '--write' in sys.argv:
        s=CPP.read_text(encoding='utf-8'); CPP.write_text(s.replace('};\n// clang-format on',cpp(n)+'};\n// clang-format on',1),encoding='utf-8')
        s=HEADER.read_text(encoding='utf-8'); HEADER.write_text(re.sub(r'PLATE_COUNT = \d+',f'PLATE_COUNT = {len(D)+1}',s),encoding='utf-8')
        s=OWN.read_text(encoding='utf-8')+'\n' if OWN.exists() else ''; OWN.write_text(s+f'[{n["id"]}]\n'+'\n'.join(n['rows'])+'\n',encoding='utf-8')
        with LOCK.open('a') as f: f.write(f'{len(D)} {n["id"]} {fingerprint(n["rows"])}\n')
        assert read_plates()[n['id']]['rows']==n['rows']
        print(f'Added as {n["id"]}. Next: firmware/test/run.sh accept, and letters.py {n["id"]} for the print file')
    else: print('Nothing saved. With --write it goes into the firmware as a plate of its own')
