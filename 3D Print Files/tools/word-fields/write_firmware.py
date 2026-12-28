# Writes the word fields in seven languages to the firmware: src/plates.cpp and plates/2026*.txt. English entries stay as they are.
# Stops before writing if a fixed plate would get other letters
import re,sys
sys.path.insert(0,sys.path[0]); from finish import *
R=sys.path[0]+'/../../../firmware/'
FILES=(('horizon','2026'),('full','2026full'),('office','2026office'))
t=open(R+'src/plates.cpp',encoding='utf-8').read()
lock=firmware_plates.locked()
i=[t.index(f'    {{"en{f}"') for _,f in FILES]+[re.search(r'^    \{"\w+-\d+"|^};\n// clang-format on',t,re.M).start()]   # adapted plates follow
out=''; files={}
for (k,f),a,b in zip(FILES,i,i[1:]):
    out+=re.split(r'(?=^    \{"\w\w2026)',t[a:b],flags=re.M)[1]
    p=R+f'plates/{f}.txt'; text=open(p,encoding='utf-8').read().split('\n\n')[0].strip()
    for l in 'de es fr it nl sv pl'.split():
        A,s,ph,best,n=entry(l,k); out+=s
        if l+f in lock and lock[l+f][1]!=firmware_plates.fingerprint(A): sys.exit(f'{l+f} is fixed and would get other letters. Nothing written. Use adapt.py for other words')
        text+=f'\n\n[{l}]\n'+'\n'.join(A)
        print(l,k,len(ph),'phrases,',n,'filler letters')
    files[p]=text+'\n'
for p,text in files.items(): open(p,'w',encoding='utf-8').write(text)
open(R+'src/plates.cpp','w',encoding='utf-8').write(t[:i[0]]+out+t[i[3]:])
