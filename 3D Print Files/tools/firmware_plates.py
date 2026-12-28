# Reads and writes the front plates of the firmware: ../../firmware/src/plates.cpp and ../../firmware/plates.
# plates/locked.txt fixes number and letters of every plate, because printed fronts and saved settings depend on them
import re
from pathlib import Path
FW=Path(__file__).resolve().parent/'../../firmware'
CPP,HEADER,LOCK,OWN=FW/'src/plates.cpp',FW/'src/plates.h',FW/'plates/locked.txt',FW/'plates/own.txt'
FIELDS='id name letter_rows rows always hours one steps minutes wifi extra today tomorrow single boss'.split()

def read_plates():
    # {id: plate} in the order of the firmware
    t=CPP.read_text(encoding='utf-8')
    for name,text in re.findall(r'^#define (\w+)[ \\\n]+((?:.*\\\n)*.*)\n',t,re.M): t=re.sub(rf'^( +){name}\b',lambda m:m[1]+text,t,flags=re.M)
    t=t[t.index('const Plate plates[PLATE_COUNT] = {'):t.index('// clang-format on')]; t=t[t.index('{'):]
    out=[]; stack=[out]
    for s,w,b in re.findall(r'"([^"]*)"|(\w+)|([{}])',re.sub(r'//[^"\n]*$','',t,flags=re.M)):
        if b=='{': stack[-1].append([]); stack.append(stack[-1][-1])
        elif b=='}': stack.pop()
        else: stack[-1].append({'nullptr':None,'true':True,'false':False}.get(w,int(w) if w.isdigit() else w) if w else s)
    d={}
    for e in out[0]:
        p=dict(zip(FIELDS,e+[None]*(len(FIELDS)-len(e)))); p['extra']=[tuple(x+[False]*(4-len(x))) for x in p['extra']]; d[p['id']]=p
    return d

def place(rows,word):
    # "4:BIO" or "4:BIO#2" -> letters, row, column (from 0)
    r,x=word.split(':'); x,_,n=x.partition('#'); row=rows[int(r)-1]
    return x,int(r)-1,[i for i in range(16) if row.startswith(x,i)][int(n or 1)-1]

def spec(rows,text,pos):
    r,c=pos; hits=[i for i in range(16) if rows[r].startswith(text,i)]
    return f'{r+1}:{text}'+(f'#{hits.index(c)+1}' if len(hits)>1 else '')

def cpp(p):
    q=lambda s:'nullptr' if s is None else f'"{s}"'
    two=lambda l,n:(',\n      ').join(', '.join(l[x:x+n]) for x in range(0,len(l),n))
    ex=['{'+q(n)+', '+q(w)+(', true' if dated else ', false, true' if boss else '')+'}' for n,w,dated,boss in p['extra']]
    s=f'    {{"{p["id"]}", "{p["name"]}", 16,\n     {{'+two([q(r) for r in p['rows']],4)+'},\n     '+q(p['always'])+',\n     {'+two([q(h) for h in p['hours']],4)+'},\n     '+q(p['one'])
    s+=',\n     {'+two([q(x) for x in p['steps']],3)+'},\n     {'+two([q(x) for x in p['minutes']],4)+'},\n     '+q(p['wifi'])+',\n     {'+two(ex,2)+'}'
    if p['single']: return s+',\n     nullptr, nullptr, true, {'+', '.join(q(x) for x in p['boss'])+'}},\n'
    return s+',\n     '+q(p['today'])+', '+q(p['tomorrow'])+'},\n'

def fingerprint(rows):
    h=0x811c9dc5   # FNV-1a
    for b in ''.join(rows).encode(): h=(h^b)*0x01000193&0xffffffff
    return f'{h:08x}'

def locked():
    # {id: (number, fingerprint)}
    return {i:(int(n),h) for n,i,h in (z.split() for z in LOCK.read_text().splitlines() if z and z[0]!='#')}
