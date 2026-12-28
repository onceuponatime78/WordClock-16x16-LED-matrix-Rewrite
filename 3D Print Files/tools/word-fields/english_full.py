# Full Front English: placed by hand, the script finds the filler letters and simulates every minute
import random,re,string,sys
from collections import Counter
# (Zeile) Wort@Spalte; Zeitwörter mit *
L="""*IT@0 *IS@3 TODAY@6 GOOD@12
TOMORROW@0 *QUARTER@9
*TWENTY@1 MORNING@8
TEMPERATURE@0 *FIVE@12
CAR@0 NIGHT@3 *HALF@9 *TEN@13
BIO@0 *PAST@4 PLASTIC@9
WINDOW@0 *TO@8 PAPER@11
*TWELVE@0 TRASH@7 BIN@13
HOLIDAY@0 *SIX@8 *FOUR@12
*TWO@1 *ONE@3 BIRTHDAY@7
MAIL@0 *THREE@5 DOOR@11
LAUNDRY@0 *FIVE@8 *EIGHT@11
*SEVEN@0 *NINE@4 DINNER@9
READY@0 *ELEVEN@6 *TEN@13
OPEN@0 WIFI@4 *O'CLOCK@9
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
for p in ["GOOD MORNING","GOOD NIGHT","TODAY TEMPERATURE","TOMORROW TEMPERATURE","TOMORROW MORNING","TODAY MAIL","PAPER TRASH","PLASTIC TRASH","BIO TRASH","PAPER BIN","PLASTIC BIN","BIO BIN","TRASH BIN","TOMORROW PAPER TRASH","TODAY HOLIDAY","TOMORROW HOLIDAY","TODAY BIRTHDAY","TOMORROW BIRTHDAY","DOOR OPEN","WINDOW OPEN","LAUNDRY READY","DINNER READY","CAR OPEN","CAR DOOR OPEN","CAR READY","CAR TRASH"]:
    q=[rc[w] for w in p.split()];print('ok ' if q==sorted(q) else 'XX ',p)
