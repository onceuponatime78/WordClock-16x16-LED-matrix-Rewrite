# Transfers the word fields from ../../firmware/plates to the design in ../source (front.part.txt, sichtschicht.part.txt).
# Usage: letters.py [plate]. With an adapted plate such as en2026-2 the design shows it instead of en2026, to export it for
# printing; letters.py without a plate brings the original back
# The letter shapes stay as they are in the design: each is a formula b_... around [0, 0]
import re,sys
from pathlib import Path
from firmware_plates import read_plates,place
HERE=Path(__file__).resolve().parent; FW=HERE/'../../firmware'; SRC=HERE/'../source'
LANG=[('en','English'),('de','Deutsch'),('es','Español'),('fr','Français'),('it','Italiano'),('nl','Nederlands'),('sv','Svenska'),('pl','Polski')]
KIND=[('2026full','Full Front'),('2026','Bottom Half Clock'),('2026office','Office')]
NAMES={'apostroph':"'",'plus':'+','minus':'-','A_uml':'Ä','O_uml':'Ö','U_uml':'Ü','A_aku':'Á','E_aku':'É','I_aku':'Í','O_aku':'Ó','U_aku':'Ú','C_aku':'Ć','N_aku':'Ń','S_aku':'Ś',
 'E_gra':'È','U_gra':'Ù','E_zir':'Ê','N_til':'Ñ','I_zir':'Î','A_ring':'Å','A_haken':'Ą','E_haken':'Ę','L_strich':'Ł'}
def plates():
    # word fields in the order of the design: language, then kind
    d={}
    for f,_ in KIND:
        for z in (FW/f'plates/{f}.txt').read_text(encoding='utf-8').split('\n'):
            if z.startswith('['): cur=(z[1:-1],f); d[cur]=[]
            elif z: d[cur].append(z)
    for k,rows in d.items(): assert len(rows)==16 and all(len(r)==16 for r in rows),f'{k}: 16 rows of 16 letters needed'
    return [d[l,f] for l,_ in LANG for f,_ in KIND],[f'{t} {n}' for _,n in LANG for _,t in KIND]
IDS=[l+f for l,_ in LANG for f,_ in KIND]
def ten_past_ten(ids=IDS):
    # LEDs of the example in the pictures, from the word positions in the firmware
    out=[]
    for p in (read_plates()[i] for i in ids):
        words=p['always'].split()
        for w in p['steps'][2].split(): words+=p['hours'][10].split() if w=='*' else [w]
        out.append(sorted({r*16+c+i for x,r,c in (place(p['rows'],w) for w in words) for i in range(len(x))}))
    return out
def shapes(src=None):
    # {letter: (name in the design, formula)}
    src=src or (SRC/'front.part.txt').read_text(encoding='utf-8')
    return {NAMES.get(n,n):(n,f) for n,f in re.findall(r'^  let b_(\w+) = formula\(is: (.*)\)$',src,re.M)}
def block(src,fields,titles):
    s=shapes(src); shape=dict(s.values()); glyph={c:n for c,(n,_) in s.items()}
    used={c for f in fields for r in f for c in r}
    if used-set(glyph): sys.exit(f'No shape in front.part.txt for: {" ".join(sorted(used-set(glyph)))}. Add a line "let b_... = formula(is: ...)" and its name in NAMES')
    used=[c for c in glyph if c in used]
    P=lambda x,y:f'[{x:g} mm, {y:g} mm]'
    o=['  // Eigenes rundes Alphabet: jede Linie ist so breit wie die Strichbreite und hat runde Enden. Jeder Buchstabe liegt um [0, 0]']
    o+=[f'  let b_{n} = formula(is: {g})' for n,g in shape.items()]
    o+=['  // Plätze der LEDs, von vorn gesehen: q[0] ist links oben, q[15] rechts oben, q[255] rechts unten',
        '  let q = ['+', '.join(P(-75+10*c,75-10*r) for r in range(16) for c in range(16))+']','  let ab = [1000 mm, 1000 mm]',
        '  let feld = (sprache - 1) * 3 + layout - 1',
        '  // Je Buchstabe eine Zeile: seine Plätze in jedem Wortfeld. '+'; '.join(f'{i}: {t}' for i,t in enumerate(titles)),
        '  // why: kommt ein Buchstabe in einem Wortfeld nicht vor, liegt er bei ab weit neben der Front und schneidet nichts.']
    for c in used:
        l=[[r*16+k for r in range(16) for k in range(16) if f[r][k]==c] for f in fields]
        o.append(f'  let o_{glyph[c]} = ['+', '.join('['+(', '.join(f'q[{i}]' for i in x) or 'ab')+']' for x in l)+']')
    n=[' + '.join(f'repeat(b_{glyph[x]}(), at: o_{glyph[x]}[feld])' for x in used[i:i+6]) for i in range(0,len(used),6)]
    o+=[f'  let gruppe_{i+1} = formula(is: {x})' for i,x in enumerate(n)]
    o.append('  let field = formula(is: mirror('+' + '.join(f'gruppe_{i+1}()' for i in range(len(n)))+', across: y))')
    return '\n'.join(o)+'\n'
if __name__=='__main__':
    fields,titles=plates(); ids=IDS[:]
    if len(sys.argv)>1:
        own=read_plates().get(sys.argv[1]); root=sys.argv[1].rsplit('-',1)[0]
        if not own or root not in IDS: sys.exit(f'No adapted plate "{sys.argv[1]}"')
        i=IDS.index(root); ids[i]=own['id']; fields[i]=own['rows']; titles[i]=own['name']
    an='  let an = ['+', '.join('['+', '.join(f'q[{i}]' for i in x)+']' for x in ten_past_ten(ids))+']\n'
    for f in('front','sichtschicht'):
        p=SRC/f'{f}.part.txt'; s=p.read_text(encoding='utf-8')
        a=s.index('  // Eigenes rundes Alphabet'); b=re.search(r'^  let field = .*\n',s,re.M).end()
        n=s[:a]+block(s,fields,titles)+s[b:]; n=re.sub(r'^  let an = .*\n',lambda m:an,n,flags=re.M)
        print(p.name,'unchanged' if n==s else 'updated'); p.write_text(n,encoding='utf-8')
