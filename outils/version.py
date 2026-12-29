"""Prépare une nouvelle version.

  python3 outils/version.py 1.2.0   change le numéro dans src/version.h (à faire avant de construire)
  python3 outils/version.py         une fois telecharger/Parlote.exe enregistré et envoyé : écrit l'annonce docs/version.json

L'annonce donne l'adresse du fichier dans son commit : elle désigne toujours le même contenu, quoi qu'il arrive ensuite sur main."""
import sys,re,json,hashlib,subprocess
from pathlib import Path
R=Path(__file__).resolve().parent.parent; H=R/'src/version.h'; X='telecharger/Parlote.exe'
def git(*a,**k): return subprocess.run(['git','-C',str(R),*a],check=True,capture_output=True,**k).stdout
def nombre(v): return tuple(map(int,v.split('.')))
def dire(m): sys.exit(m)
t=H.read_text(encoding='utf-8'); v=re.search(r'#define VERSION "([\d.]+)"',t)[1]
if len(sys.argv)>1:
    n=sys.argv[1]
    if not re.fullmatch(r'\d{1,4}\.\d{1,4}\.\d{1,4}',n) or nombre(n)<=nombre(v): dire(f'Il faut un numéro comme 1.2.0, plus grand que {v}.')
    H.write_text(re.sub(r'VERSION_RC .*','VERSION_RC '+n.replace('.',',')+',0',t.replace(f'"{v}"',f'"{n}"')),encoding='utf-8'); dire(f'{v} → {n}. Reste à compléter CHANGELOG.md et à construire.')
if git('status','--porcelain','--',X): dire(X+' a changé : enregistre-le d’abord dans un commit.')
c=git('log','-1','--format=%H','--',X,text=True).strip(); b=git('show',f'{c}:{X}')
if f'Parlote/{v}'.encode('utf-16-le') not in b: dire(f'{X} n’est pas la version {v}.')
if not git('branch','-r','--contains',c): dire('Envoie d’abord ce commit sur GitHub : sinon l’adresse du fichier n’existe pas encore.')
if f'## {v}' not in (R/'CHANGELOG.md').read_text(encoding='utf-8'): dire(f'CHANGELOG.md ne parle pas de la version {v}.')
a=dict(version=v,url=f'https://github.com/RahWo2/parlote/raw/{c}/{X}',taille=len(b),sha256=hashlib.sha256(b).hexdigest())
(R/'docs/version.json').write_text(json.dumps(a,indent=1)+'\n',encoding='utf-8'); print(json.dumps(a,indent=1))
