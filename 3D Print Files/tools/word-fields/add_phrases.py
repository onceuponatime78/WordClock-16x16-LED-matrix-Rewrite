# Adds phrases to front plates that exist already, from words that are on them anyway. No letter changes, so printed fronts get them
# with an update of the firmware. Usage: add_phrases.py [--write]. Phrases that a plate has already are left alone.
# New phrases only go to the end of the list: the clock saves the numbers of the ones that are switched on.
import sys
sys.path[:0]=[sys.path[0]+'/..']
from firmware_plates import *
MOST=25   # phrases of a plate. The clock has 30 places, the rest is for texts of its owner
# * = with TODAY or TOMORROW in the calendar. BOSS stands for LADY and LADY BOSS, too
OWN='''
en2026 en2026full: GOOD DAY, GOOD HOLIDAY, TRASH DAY*, BIRTHDAY DINNER*, HOLIDAY DINNER*, CAR OPEN, CAR DOOR OPEN, CAR WINDOW OPEN, WIFI READY
de2026 de2026full: GUTEN TAG, AUTO OFFEN, AUTO TÜR OFFEN, AUTO FENSTER OFFEN, MÜLL TONNE*, ESSEN
es2026 es2026full: BUEN DÍA, COCHE PUERTA ABIERTA, COCHE VENTANA ABIERTA, PUERTA COCHE ABIERTA, VENTANA COCHE ABIERTA, BASURA LISTA, CENA
fr2026 fr2026full: JOUR FÉRIÉ, AUTO OUVERTE, PORTE AUTO OUVERTE, FENÊTRE AUTO OUVERTE, POUBELLE OUVERTE, POUBELLE PRÊTE, DÎNER
it2026 it2026full: AUTO APERTA, AUTO PORTA APERTA, AUTO FINESTRA APERTA, FINESTRA AUTO APERTA, CENA COMPLEANNO*, POSTA PRONTA, CENA
nl2026 nl2026full: GOEDE DAG, AUTO OPEN, AUTO DEUR OPEN, RAAM AUTO OPEN, AFVAL DAG*, FEESTDAG ETEN*, VERJAARDAG ETEN*, ETEN
sv2026 sv2026full: GOD DAG, GOD HELG, GOD MAT, BIL ÖPPEN, BIL DÖRR ÖPPEN, BIL FÖNSTER ÖPPET, HELG
pl2026 pl2026full: AUTO OTWARTE, DRZWI AUTO OTWARTE, AUTO OKNO OTWARTE, OKNO
en2026office: READY FOR THE BOSS, NOT READY FOR THE BOSS, DO NOT BLAME THE BOSS, LOOK OUT THE BOSS, NOT NOW, NO MORE TALK, OUT OF COFFEE, DO NOT DISTURB THE NAP
de2026office: BOSS NICHT STÖREN, BOSS IM MEETING, BOSS HAT FEIERABEND, BITTE NICHT FRAGEN, KEINE ZEIT FÜR KAFFEE, MEHR PIZZA, JETZT KAFFEE, ZEIT FÜR FEIERABEND
es2026office: REUNIÓN CON BOSS, CULPA DE BOSS, HORA DE SIESTA, HORA DE REUNIÓN, FIN DE REUNIÓN, SIN CAFÉ, SIN REUNIÓN, PASA CON CALMA
fr2026office: RÉUNION AVEC BOSS, PAUSE AVEC BOSS, FAUTE DE CAFÉ, PAS DE CAFÉ, PAS DE WIFI, PLUS DE PIZZA, BONNE SIESTE, BONNE RÉUNION
it2026office: NIENTE CAFFÈ, NIENTE PIZZA, NIENTE WIFI, NIENTE RIUNIONE, PAUSA PISOLINO, COLPA DEL CAFFÈ, BUONA RIUNIONE, PIZZA IN RIUNIONE
nl2026office: SCHULD VAN BOSS, HELP BOSS, GEEN WIFI, GEEN PAUZE, GEEN OVERLEG, MEER PIZZA, KOFFIE NU, PAUZE NU
sv2026office: STÖR INTE BOSS, HJÄLP BOSS, SNART FIKA, FIKA NU, SNART MÖTE, DAGS FÖR MÖTE, DAGS FÖR HELG, MER PIZZA
pl2026office: BOSS NIE WIE, BOSS NIE MYŚLI, SPOTKANIE TERAZ, TERAZ DRZEMKA, TERAZ KAWA, BEZ WIFI
de2025: ZEIT ZUM ZOCKEN, ZUM FRISEUR, FRISEUR TERMIN, WERKSTATT TERMIN, AUTO WERKSTATT, WLAN NEUSTART, MÜLL RAUS
en2025: LUNCH TIME, DOWNLOAD UPDATE, RESET ALARM, RESET WIFI, RESTART WIFI, RESTART WORDCLOCK, UPDATE WORDCLOCK, DOOR
es2025: REINICIAR WIFI, REINICIAR WORDCLOCK, RESET WIFI, RESET ALARMA
fr2025: TELECHARGEMENT MAJ, MAJ WORDCLOCK, REDEMARRAGE WIFI, REDEMARRAGE WORDCLOCK
it2025: ORA PRANZO, AGGIORNAMENTO WIFI, AGGIORNAMENTO WORDCLOCK, RIPRISTINA WORDCLOCK
nl2025: LUNCH TIJD, VAKANTIE TIJD, DOWNLOAD UPDATE, RESET WIFI, HERSTART WIFI, HERSTART WORDCLOCK
sv2025: LUNCHTID, LADDA NER UPDATE, DÖRR
pl2024: RESET WIFI, RESET ALARM, UPDATE WORDCLOCK
en2026: DINNER*
de2026: BIO MÜLL*, GEBURTSTAG ESSEN*, WÄSCHE*
de2026full: BIO MÜLL*, WÄSCHE*
es2026 es2026full: ROPA*, COCHE, VENTANA
fr2026: POUBELLE PAPIER*, POUBELLE PLASTIQUE*, LINGE*
fr2026full: DÎNER ANNIVERSAIRE, LINGE*, FENÊTRE
it2026 it2026full: AUTO, FINESTRA
nl2026full: GFT AFVAL*, WAS
sv2026 sv2026full: MAT, BIL
pl2026 pl2026full: DRZWI OKNO OTWARTE
en2026office: PANIC TIME
nl2026office: WEEKEND NU
pl2026office: SPOTKANIE BEZ PANIKI, BOSS DRZEMKA, BOSS PRACA ZDALNA
de2025: WORDCLOCK NEUSTART, NEUSTART, MÜLL
es2025: HORA ALMUERZO, RESET WORDCLOCK
fr2025: MAJ WIFI
it2025: VIENI A PRANZO
nl2025: UPDATE WORDCLOCK, RESET WORDCLOCK
sv2025: WORDCLOCK UPDATE
pl2024: RESET WORDCLOCK, UPDATE WIFI'''

def times(p):
    # all sets of cells that show a time
    at=lambda s:{(r,c+i) for w in (s or '').split() if w not in '*+' for x,r,c in [place(p['rows'],w)] for i in range(len(x))}
    always=at(p['always'])|{q for m in p['minutes'] for q in at(m)}
    for h in range(24):
        for k,s in enumerate(p['steps']):
            n=(h+('+' in s))%24; n=n-12 if n>12 else n
            yield always|at(s)|at(p['one'] if n==1 and not k and p['one'] else p['hours'][n])

def find(p,phrase,near):
    # places of the words, or None: in the order of reading, with a gap, and never where the time lights up
    tail=[]; words=phrase.split()
    whom=[[place(p['rows'],w) for w in b.split()] for b in p['boss']] if p['single'] and 'BOSS' in words else [[]]
    def search(i,done,who):
        if i==len(words): return done
        options=who if words[i]=='BOSS' and who else None
        if options:
            row=[(x,r,c) for x,r,c in options]
            ok=not done or all((r,c)>(done[-1][1],done[-1][2]) and (r>done[-1][1] or c>done[-1][2]+len(done[-1][0])) for x,r,c in row[:1])
            return search(i+1,done+row,who) if ok else None
        for r in range(len(p['rows'])):
            for c in range(16):
                w=words[i]
                if not p['rows'][r].startswith(w,c) or any((r,c+k) in near for k in range(len(w))): continue
                if done and not(r>done[-1][1] or (r==done[-1][1] and c>done[-1][2]+len(done[-1][0]))): continue
                if found:=search(i+1,done+[(w,r,c)],who): return found
    all_=[search(0,[],b) for b in whom]
    if not all(all_): return None
    plain=[[(x,r,c) for x,r,c in a if not(b and (x,r,c) in b)] for a,b in zip(all_,whom)]
    # one place for all of BOSS, LADY and LADY BOSS
    for q in plain:
        if all(q==o or fits(q,words,b) for o,b in zip(plain,whom)): return q
def fits(q,words,who):
    line=[]; rest=iter(q)
    for w in words: line+=who if w=='BOSS' else [next(rest)]
    return all(r2>r or (r2==r and c2>c+len(x)) for (x,r,c),(_,r2,c2) in zip(line,line[1:]))

if __name__=='__main__':
    t=CPP.read_text(encoding='utf-8'); D=read_plates(); total=0
    for line in OWN.strip().split('\n'):
        ids,wishes=line.split(':',1)
        for i in ids.split():
            p=D[i]; names=[e[0] for e in p['extra']]; new=[]; out=[]
            lit=set().union(*times(p)); near=lit|({(r,c+d) for r,c in lit for d in(-1,1)} if '2026' in i else set())
            for w in wishes.split(','):
                name=w.strip().rstrip('*'); dated=w.strip()[-1]=='*'
                if name in names: continue
                q=find(p,name,near)
                if q and dated:   # TODAY and TOMORROW stand before it
                    for d in(p['today'],p['tomorrow']):
                        x,r,c=place(p['rows'],d)
                        if not(q[0][1]>r or (q[0][1]==r and q[0][2]>c+len(x))): q=None; break
                if not q or len(names)+len(new)>=MOST: out.append(name); continue
                new.append((name,' '.join(spec(p['rows'],x,(r,c)) for x,r,c in q),dated,bool(p['single']) and 'BOSS' in name.split()))
            total+=len(new); print(f'{i}: {len(names)} + {len(new)}, free for own texts: {30-len(names)-len(new)}'+(f'; not possible: {", ".join(out)}' if out else ''))
            for n,s,_,_ in new: print('     ',n,'|',s)
            if not new: continue
            start=t.index(f'    {{"{i}"'); last=p['extra'][-1]; at=t.index('}',t.index(f'{{"{last[0]}", "{last[1]}"',start))+1
            two=[', '.join('{'+f'"{n}", "{s}"'+(', true' if d else ', false, true' if b else '')+'}' for n,s,d,b in new[k:k+2]) for k in range(0,len(new),2)]
            t=t[:at]+''.join(',\n      '+x for x in two)+t[at:]
    print(total,'phrases')
    if '--write' in sys.argv: CPP.write_text(t,encoding='utf-8')
