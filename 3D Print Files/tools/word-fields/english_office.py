# Office English: placed by hand, the script finds the filler letters and simulates every minute
import random,re,string,sys
from collections import Counter
# (Zeile) Wort@Spalte; Zeitwörter mit *
L="""*IT@0 *IS@3 DO@6 NOT@9 NO@9 LOOK@12
DISTURB@0 *QUARTER@9
*TWENTY@1 SEND@8 BUSY@12
READY@0 FOR@6 *FIVE@12
BLAME@0 OUT@5 *HALF@9 *TEN@13
OF@0 *PAST@4 HELP@9 THE@13
MORE@0 NAP@4 *TO@8 PANIC@11
*TWELVE@0 PIZZA@7 LADY@12
MEETING@0 *SIX@8 *FOUR@12
*TWO@1 *ONE@3 COFFEE@7 NOW@13
BOSS@0 *THREE@5 BINGO@11
WEEKEND@0 *FIVE@8 *EIGHT@11
*SEVEN@0 *NINE@4 OFFICE@9
TIME@0 *ELEVEN@6 *TEN@13
WIFI@0 TALK@4 *O'CLOCK@9
*+1234@0 *MINUTES@6""".split('\n')
P=[(w.strip('*').split('@')[0],r,int(w.split('@')[1]),w[0]=='*') for r,l in enumerate(L) for w in l.split()]
g=[[None]*16 for _ in range(16)]
for w,r,c,t in P:
    for i,ch in enumerate(w):
        assert c+i<16 and g[r][c+i] in (None,ch),(w,r,c); g[r][c+i]=ch
free=[(r,c) for r in range(16) for c in range(16) if g[r][c] is None]
print(len(free),'free')
for w,r,c,t in P:
    for W,R,C,T in P:
        if R==r and t!=T and C>=c: assert C>c+len(w),('kein Abstand',w,W)
if len(sys.argv)>1 or 1:
    words={w.strip().upper() for w in open('/usr/share/dict/words') if 4<=len(w.strip())<=9}
    short=set("ASS SEX FAT GUN DIE FAG GAY TIT CUM PEE POO WAR SAD BAD MAD CAT DOG CUP BUS CAB JOB LAP MAP PEN SUN WIN ZIP BED BOX FOX JAM RUM GYM ICE FLY DRY SKY TOP CAP CAN ACT ART AGE RED LED BAG GAS MUD NAZI".split())
    used=Counter(ch for r in g for ch in r if ch);F=set(free);random.seed(11);best=None
    need=[c for c in string.ascii_uppercase if not used[c]];print('nicht in Wörtern',need)
    for t in range(6000):
        a=[r[:] for r in g];cnt=Counter()
        ok=True
        for r,c in random.sample(free,len(free)):
            nb={a[y][x] for y in(r-1,r,r+1) for x in(c-1,c,c+1) if 0<=y<16 and 0<=x<16}
            o=[l for l in "BCFGJLMNPQUVWXZKHD" if l not in nb and cnt[l]<3 and not(l=='D' and c and (r,c-1) not in F)]
            if not o: ok=False;break
            l=random.choice(o);a[r][c]=l;cnt[l]+=1
        if not ok: continue
        A=[''.join(r) for r in a]
        if A[14][8] in 'GNTSD': continue
        lines=[(A[r],[(r,c) for c in range(16)]) for r in range(16)]+[(''.join(A[r][c] for r in range(16)),[(r,c) for r in range(16)]) for c in range(16)]
        h=[s[i:i+n] for s,p in lines for n in range(3,10) for i in range(17-n) if (s[i:i+n] in (short if n==3 else words)) and any(q in F for q in p[i:i+n])]
        k=(sum(l not in cnt for l in need),len(h),-len(cnt))
        if best is None or k<best[0]: best=(k,A,h)
    print(best[0],best[2]);G=best[1]
print('\n'.join(G)); assert set(string.ascii_uppercase)<=set(''.join(G))
# Simulation
pos={}
for w,r,c,t in P: pos.setdefault((w,t),[]).append((r,c))
H=['TWELVE','ONE','TWO','THREE','FOUR','FIVE','SIX','SEVEN','EIGHT','NINE','TEN','ELEVEN']
M={0:[],5:['FIVE'],10:['TEN'],15:['QUARTER'],20:['TWENTY'],25:['TWENTY','FIVE'],30:['HALF'],35:['TWENTY','FIVE'],40:['TWENTY'],45:['QUARTER'],50:['TEN'],55:['FIVE']}
def cells(t):
    h,m=divmod(t,60);f=m//5*5;k=m%5;hw=H[(h+(f>30))%12];o=[]
    seq=[('IT',0),('IS',0)]+[(w,0) for w in M[f]]+([('PAST' if f<=30 else 'TO',0)] if f else [])+[(hw,-1)]+([("O'CLOCK",0)] if not f else [])
    for w,i in seq:o.append((w,*pos[(w,True)][i]))
    if k:o+=[('+',15,0),(str(k),15,k),('MINUTE' if k==1 else 'MINUTES',15,6)]
    return o
seen={};span=[]
val={w:i for i,w in enumerate(H)};MV={'FIVE':5,'TEN':10,'QUARTER':15,'TWENTY':20,'HALF':30}
for t in range(720):
    o=cells(t);assert o==sorted(o,key=lambda q:(q[1],q[2])),(t,o)
    s={(r,c+i) for w,r,c in o for i in range(len(w))};assert len(s)==sum(len(w) for w,_,_ in o)
    tok=' '.join(''.join(G[r][c] if (r,c) in s else ' ' for c in range(16)) for r in range(16)).split()
    assert tok==' '.join(q[0] for q in o).replace('+ 1','+1').split(),(t,tok)
    x=[q[0] for q in o][2:];k=0
    if '+' in x:i=x.index('+');k=int(x[i+1]);x=x[:i]
    if x[-1]=="O'CLOCK":v=val[x[0]]*60
    else:
        d='PAST' if 'PAST' in x else 'TO';i=x.index(d);v=val[x[i+1]]*60+(1 if d=='PAST' else -1)*sum(MV[q] for q in x[:i])
    assert (v+k)%720==t
    assert frozenset(s) not in seen;seen[frozenset(s)]=t
    span.append(([r for _,r,_ in o if r<15]))
print('720 ok, tiefste Zeile Mittel',sum(max(s) for s in span)/720+1, 'obere Hälfte Wörter',sum(sum(r<8 for r in s) for s in span)/sum(map(len,span)))
T={}
for t in range(720):
    for w,r,c in cells(t): 
        for i in range(len(w)): T[r]=T.get(r,0)+1
print('Leuchtanteil je Zeile',{r+1:round(100*n/sum(T.values())) for r,n in sorted(T.items())})
rc={}
for w,r,c,t in P: 
    if not t: rc[w]=(r,c)
for p in ['DO NOT DISTURB', 'DO NOT DISTURB THE BOSS', 'DO NOT PANIC', 'LOOK BUSY', 'BUSY', 'NOT BUSY', 'READY FOR TALK', 'NOT READY FOR TALK', 'READY FOR COFFEE', 'READY FOR NAP', 'READY FOR PIZZA', 'READY FOR WEEKEND', 'NOT READY FOR MEETING', 'SEND HELP', 'SEND HELP NOW', 'SEND MORE COFFEE', 'SEND PIZZA', 'SEND MORE PIZZA', 'BLAME THE BOSS', 'BLAME THE WIFI', 'DO NOT BLAME THE WIFI', 'BLAME THE MEETING', 'OUT OF OFFICE', 'OUT OF COFFEE', 'OUT OF PIZZA', 'NO MORE MEETING', 'NO COFFEE', 'NO WIFI', 'NO PANIC', 'MEETING BINGO', 'COFFEE TIME', 'NAP TIME', 'PIZZA TIME', 'PANIC TIME', 'BINGO TIME', 'MEETING TIME', 'DO NOT DISTURB THE LADY', 'DO NOT DISTURB THE LADY BOSS', 'BLAME THE LADY', 'DO NOT BLAME THE LADY', 'DO NOT BLAME THE BOSS', 'BLAME THE LADY BOSS', 'SEND PIZZA NOW', 'THE BOSS', 'THE LADY', 'LADY BOSS', 'THE LADY BOSS', 'NOT NOW']:
    q=[rc[w] for w in p.split()];print('ok ' if q==sorted(q) and all(a[0]!=b[0] or b[1]>a[1]+len(w) for a,b,w in zip(q,q[1:],p.split())) else 'XX ',p)
