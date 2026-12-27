# Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
# Les langues de l'appli : une ligne par texte dans langues/<code>.txt, dans le même ordre que langues/fr.txt.
import os,re,json
D='/home/claude/langues/'; ORDRE=['fr','en']
def lire(c): return [s.split('\n') for s in open(D+c+'.txt',encoding='utf-8').read().strip('\n').split('\n\n')]
FR=lire('fr'); TEXTES=[x for s in FR for x in s]
def verifier(c):
    s=lire(c); e=[]
    if [len(x) for x in s]!=[len(x) for x in FR]: return [f'{c} : sections {[len(x) for x in s]} au lieu de {[len(x) for x in FR]}'],None
    l=[x for y in s for x in y]
    for i,(a,b) in enumerate(zip(TEXTES,l)):
        if sorted(set(re.findall(r'\{\d\}',a)))!=sorted(set(re.findall(r'\{\d\}',b))): e.append(f'{c} {i} : repères « {a} » / « {b} »')
        if re.search(r'["\\<>&\x00-\x1f`]',b): e.append(f'{c} {i} : caractère interdit « {b} »')
        if b!=b.strip() or not b: e.append(f'{c} {i} : vide ou espaces « {b} »')
        for m in ('Claude Code','claude.ai','Reset Token','Whisper','huggingface.co','Ctrl + V','Create'):
            if m in a and m not in b: e.append(f'{c} {i} : il manque {m} « {b} »')
        if len(b)>2.4*max(len(a),12): e.append(f'{c} {i} : très long « {b} »')
    return e,l
def toutes():
    cs=sorted(x[:-4] for x in os.listdir(D) if x.endswith('.txt')); cs=ORDRE+[c for c in cs if c not in ORDRE]; r={}
    for c in cs:
        e,l=verifier(c)
        for x in e: print('!!',x)
        if l: r[c]=l
    return r
if __name__=='__main__': r=toutes(); print(len(r),'langues,',len(TEXTES),'textes :',' '.join(r))
