# Construit le site (docs/) dans chaque langue : accueil, guide, confidentialité, conditions.
#   python3 site/construire.py                 réécrit les pages
#   python3 site/construire.py <captures>      convertit aussi <captures>/<langue>/{install,bot,call,free,ideas,projects}.png
# Les noms de boutons écrits {{Texte français}} viennent de langues/<code>.txt.
import os,re,sys,json,html,shutil,subprocess
ICI=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,ICI)
from textes import T,NOMS,EXE,MAIL; import legal
from PIL import Image
D=os.path.normpath(os.path.join(ICI,'..','docs')); CAP=sys.argv[1] if len(sys.argv)>1 else ''; LANG=os.path.join(ICI,'..','langues')
SITE='https://rahwo2.github.io/parlote/'; GH='https://github.com/RahWo2/parlote'
os.makedirs(D,exist_ok=True)
lire=lambda l:open(f'{LANG}/{l}.txt',encoding='utf-8').read().split('\n')
FR=lire('fr')
# En français, une espace insécable avant ? ! : ; » et après «, sauf dans les balises et les scripts
def insecables(x):
    return ''.join(m if m.startswith('<') else re.sub(r' (?=[?!:;»])|(?<=«) ','\u00a0',m) for m in re.findall(r'<script.*?</script>|<style.*?</style>|<[^>]*>|[^<]+',x,re.S))
def appli(l,x):
    L=lire(l)
    def m(r): c,_,v=r[1].partition('|'); return '<b>'+html.escape(L[FR.index(c)].replace('{0}',v),quote=False)+'</b>'
    x=re.sub(r'\{\{(.+?)\}\}(?!\})',m,x); return insecables(x) if l=='fr' else x
dossier=lambda l:'' if l=='en' else l+'/'
def images():
    for l in T:
        os.makedirs(f'{D}/img/{l}',exist_ok=True)
        for n in ('install','bot','call','free','ideas','projects'):
            i=Image.open(f'{CAP}/{l}/{n}.png').convert('RGB')
            if n=='install': i=i.crop((0,0,1580,i.height))
            i.save(f'{D}/img/{l}/{n}.webp',quality=86,method=6)
def img(l,n,alt,b,classe=''):
    w,h=Image.open(f'{D}/img/{l}/{n}.webp').size
    return f'<img src="{b}img/{l}/{n}.webp" width="{w//2}" height="{h//2}" alt="{html.escape(alt)}"{classe}>'
# Première visite sur une page en anglais : on va dans la langue du navigateur. Un choix fait dans le menu est toujours respecté.
VERS='''<script>(()=>{let c;try{c=localStorage.getItem("langue")}catch{}const l=(c||navigator.language||"").slice(0,2);if(["fr","es","de"].includes(l)&&!document.referrer.startsWith(location.origin+"/parlote/"))location.replace(l+"/"+"%s"+location.hash)})()</script>
'''
MENU='''<script>{const d=document.querySelector(".langue");d.addEventListener("click",e=>{const a=e.target.closest("a");if(!a)return;try{localStorage.setItem("langue",a.lang)}catch{}a.hash=location.hash});addEventListener("click",e=>{if(!d.contains(e.target))d.open=false});addEventListener("keydown",e=>{if(e.key==="Escape"&&d.open){d.open=false;d.firstElementChild.focus()}})}</script>'''
def page(l,f,titre,desc,entete,corps,js='',classe=''):
    t=T[l]; b='' if l=='en' else '../'; url=lambda x:SITE+dossier(x)+('' if f=='index.html' else f); ici='./' if f=='index.html' else f
    alt=''.join(f'<link rel="alternate" hreflang="{x}" href="{url(x)}">\n' for x in T)+f'<link rel="alternate" hreflang="x-default" href="{url("en")}">'
    lien=lambda x:(b+dossier(x) or './')+('' if f=='index.html' else f)
    if f!='index.html' and l=='en': lien=lambda x:dossier(x)+f
    menu=''.join(f'<li><a href="{lien(x)}" lang="{x}" hreflang="{x}"{" aria-current=\"true\"" if x==l else ""}>{n}</a></li>' for x,n in NOMS.items())
    guide=f'<a href="guide.html"{" aria-current=\"page\"" if f=="guide.html" else ""}>{t["guide"]}</a>'
    s=f'''<!doctype html>
<html lang="{l}">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
{VERS%('' if f=='index.html' else f) if l=='en' else ''}<title>{html.escape(titre)}</title>
<meta name="description" content="{html.escape(desc)}">
<meta property="og:title" content="{html.escape(titre)}">
<meta property="og:description" content="{html.escape(t['og'])}">
<meta property="og:image" content="{SITE}img/{l}/og.jpg">
<link rel="canonical" href="{url(l)}">
{alt}
<link rel="icon" href="{b}icone.png">
<link rel="stylesheet" href="{b}site.css">
</head>
<body{f' class="{classe}"' if classe else ''}>
<a class="passer" href="#contenu">{t['passer']}</a>
<header class="large">
  <nav class="barre"><a class="marque" href="./">Parlote</a>{guide}<a href="{GH}">{t['code']}</a><details class="langue"><summary aria-label="{t['langue']}: {NOMS[l]}">{NOMS[l]}</summary><ul>{menu}</ul></details></nav>
{entete}
</header>
{corps}
<footer class="large">
  <p class="liens"><a href="guide.html">{t['guide']}</a><a href="privacy.html">{t['conf']}</a><a href="terms.html">{t['cond']}</a><a href="mailto:parlote.contact@gmail.com">{t['contact']}</a><a href="{GH}/blob/main/LICENSE">{t['gpl']}</a><a href="{GH}/blob/main/THIRD-PARTY-LICENSES.md">{t['tiers']}</a></p>
  <p>{t['pied']}</p>
</footer>
{MENU}
{js}</body>
</html>
'''
    os.makedirs(f'{D}/{dossier(l)}',exist_ok=True); open(f'{D}/{dossier(l)}{f}','w',encoding='utf-8').write(appli(l,s))
DEMO='''<script>
{
const X=%s, $=i=>document.getElementById(i), un=(t,c,x)=>{const e=document.createElement(t);if(c)e.className=c;if(x)e.textContent=x;return e};
$("dits").append(...X.dits.map(([q,t])=>{const d=un("div","dit"+(q===X.moi?" moi":"")),p=un("span");p.append(un("span","mots",t));d.append(un("b","",q),p);return d}));
const choisir=(n,neuf)=>{ [...$("dits").children].forEach((d,i)=>d.classList.toggle("on",X.dits[i][2]===n)); [...$("themes").children].forEach((b,i)=>b.setAttribute("aria-pressed",i===n)); const [nom,l]=X.themes[n], p=$("prompt"); p.textContent=X.debut.replace("{t}",nom)+"\\n\\n"+l.map(([t,d],i)=>`${i+1}. ${t}\\n${d}`).join("\\n\\n")+"\\n\\n"+X.fin; p.classList.remove("neuf"); if(neuf){ void p.offsetWidth; p.classList.add("neuf") } };
$("themes").append(...X.themes.map(([n,l],i)=>{const b=un("button","",n);b.append(un("small","",l.length+" "+X.idees));b.onclick=()=>choisir(i,true);return b}));
choisir(0);
}
</script>
'''
SUIVI='''<script>{const S=[...document.querySelectorAll(".etape")],A=[...document.querySelectorAll(".sommaire a")],m=()=>{let k=0;S.forEach((s,i)=>{if(s.getBoundingClientRect().top<innerHeight*.35)k=i});if(scrollY+innerHeight>=document.documentElement.scrollHeight-4)k=S.length-1;A.forEach((a,i)=>i===k?a.setAttribute("aria-current","true"):a.removeAttribute("aria-current"))};addEventListener("scroll",m,{passive:true});addEventListener("resize",m);m()}</script>
'''
IDS=['install','bot','notes','sort','prompt','projects']
if CAP: images()
for f in ('site.css',): shutil.copy(f'{ICI}/{f}',f'{D}/{f}')
for l,t in T.items():
    b='' if l=='en' else '../'; li=lambda x:'\n'.join(f'      <li>{y}</li>' for y in x)
    page(l,'index.html',t['titre'],t['desc'],f'''  <div class="haut">
    <h1>{t['h1']}</h1>
    <div>
      <p>{t['intro']}</p>
      <a class="gros" href="{EXE}">{t['telecharger']}</a><a class="suite" href="guide.html">{t['lire']}</a>
      <small>{t['petit']}</small>
      <p class="besoin">{t['besoin']}</p>
    </div>
  </div>
  <section class="demo" aria-label="{t['exemple']}">
    <div><h2>{t['dit']}</h2><div id="dits"></div></div>
    <div><h2>{t['themes']}</h2><div class="themes" id="themes"></div></div>
    <div><h2>{t['prompt']}</h2><p id="prompt" aria-live="polite"></p></div>
  </section>
  <p class="note">{t['note']}</p>''',f'''<main id="contenu">
<section class="jaune"><div class="large">
  <h2>{t['etapes']}</h2>
  <ol class="trois">
{chr(10).join(f"    <li><b>{x}</b>{y}</li>" for x,y in t['e'])}
  </ol>
</div></section>
<section class="vue large">
  <h2>{t['main']}</h2>
  <p>{t['maint']}</p>
  {img(l,'ideas',t['altvue'],b)}
</section>
<section class="papier"><div class="large deux">
  <div>
    <h2>{t['sort']}</h2>
    <ul>
{li(t['sortl'])}
    </ul>
    <p>{t['accord']}</p>
  </div>
  <div id="install">
    <h2>{t['inst']}</h2>
    <ul>
{li(t['instl'])}
    </ul>
    <a class="gros" href="{EXE}">{t['telecharger']}</a><a class="suite" href="guide.html">{t['lire']}</a>
  </div>
</div></section>
</main>''',DEMO%json.dumps(t['demo'],ensure_ascii=False))
    g=t['g']; E=''
    for n,(i,s) in enumerate(zip(IDS,g['s']),1):
        titre,points,cap,alt=s[:4]; reste=s[4] if len(s)>4 else None
        E+=f'<section class="etape" id="{i}">\n<h2><i>{n}</i>{titre}</h2>\n'
        if points: E+='<ul>\n'+'\n'.join(f'<li>{x}</li>' for x in points)+'\n</ul>\n'
        if isinstance(reste,list): E+='<div class="choix">\n'+'\n'.join(f'<div><h3>{x}</h3><p>{y}</p></div>' for x,y in reste)+'\n</div>\n'
        elif reste: E+=f'<p class="plus">{reste}</p>\n'
        E+=f'<figure{" class=\"petit\"" if cap in ("bot","install") else ""}>{img(l,cap,"",b,"" if n<2 else " loading=\"lazy\"")}<figcaption>{alt}</figcaption></figure>\n</section>\n'
    E+=f'<section class="etape" id="help">\n<h2>{g["souci"]}</h2>\n<dl class="soucis">\n'+'\n'.join(f'<div><dt>{x}</dt><dd>{y}</dd></div>' for x,y in g['q'])+f'\n</dl>\n<p class="fin"><a class="gros" href="{EXE}">{t["telecharger"]}</a></p>\n</section>'
    som=''.join(f'<li><a href="#{i}"><span><span class="mots">{s[0]}</span></span></a></li>' for i,s in zip(IDS,g['s']))+f'<li><a href="#help"><span><span class="mots">{g["souci"]}</span></span></a></li>'
    page(l,'guide.html',g['titre']+' | Parlote' if 'Parlote' not in g['titre'] else g['titre'],g['desc'],f'''  <div class="titre"><h1>{g['titre']}</h1><p>{g['intro']}</p><p>{g['faut']}</p></div>''',f'''<main id="contenu" class="papier"><div class="large guide">
<nav aria-label="{t['guide']}"><ol class="sommaire">{som}</ol></nav>
<div>
{E}
</div>
</div></main>''',SUIVI)
    for f,k,X in (('privacy.html','conf',legal.P),('terms.html','cond',legal.C)):
        page(l,f,t[k]+' | Parlote',t[k]+', Parlote',f'''  <div class="titre"><h1>{t[k]}</h1><p>{t['majv' if k=='conf' else 'maj']}</p></div>''',f'<main id="contenu" class="papier"><div class="texte">\n{X[l].strip().replace("@@MAIL@@",MAIL).replace("@@SORTIR@@",lire(l)[FR.index("Se déconnecter")])}\n</div></main>',classe='juridique')
print('site écrit dans docs/')
