# Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
import base64,re,json,sys
from PIL import Image, ImageDraw
sys.path.insert(0,'/home/claude/outils'); from langues import toutes,TEXTES,FR
b=lambda p:base64.b64encode(open(p,'rb').read()).decode()
F='/home/claude/polices/'
# icône : deux voix, l'une surlignée
S=1024; im=Image.new('RGBA',(S,S),(0,0,0,0)); d=ImageDraw.Draw(im); d.rounded_rectangle((32,32,S-32,S-32),220,fill=(20,33,59,255))
for x,h,c in((210,150,0),(340,300,0),(470,210,0),(600,330,0),(730,170,0)):
    d.rounded_rectangle((x,500-h,x+84,500),42,fill=(255,225,74,255))
for x,h in((210,210),(340,140),(470,300),(600,180),(730,250)):
    d.rounded_rectangle((x,530,x+84,530+h),42,fill=(98,214,184,255))
im.resize((256,256),Image.LANCZOS).save('/home/claude/src/parlote.ico',sizes=[(16,16),(24,24),(32,32),(48,48),(64,64),(128,128),(256,256)])
im.resize((128,128),Image.LANCZOS).save('/tmp/icone.png')
# polices : les morceaux utiles, chacun avec les lettres qu'il couvre
P=[]
for fam,nom,parts,g in (('Bricolage','bricolage-grotesque',('latin-ext','vietnamese','latin'),'200 800'),('Literata','literata',('cyrillic','greek','latin-ext','vietnamese','latin'),'200 900')):
    css=open(F+nom+'.css').read(); base=nom
    for q in parts:
        u=re.search(re.escape(f'{base}-{q}-wght-normal.woff2')+r'.*?unicode-range:\s*([^;]+);',css,re.S)[1]
        P.append(f'@font-face{{font-family:{fam};src:url(data:font/woff2;base64,{b(F+base+"-"+q+"-wght-normal.woff2")}) format("woff2");font-weight:{g};unicode-range:{re.sub(chr(92)+"s","",u)}}}')
L=toutes()
s=open('/home/claude/src/page.src.html').read().replace('@@TRI@@','/*garde*/'+open('/home/claude/src/tri.js').read()+'/*fin*/')
# chaque texte devient un repère \x01numéro\x02, que l'appli remplace par la langue choisie
i=s.index('<script>'); h,j=s[:i],s[i:]; vus=set(); G=[]
def cacher(m): G.append(m[0]); return f'\x03{len(G)-1}\x04'
j=re.sub(r'/\*garde\*/.*?/\*fin\*/',cacher,j,flags=re.S)
for n in sorted(range(len(TEXTES)),key=lambda n:-len(TEXTES[n])):
    t=TEXTES[n]; k=f'\x01{n}\x02'
    for a,z in (('"','"'),):
        if a+t+z in j: vus.add(n); j=j.replace(a+t+z,a+k+z)
    for a,z in (('>','<'),('"','"')):
        if a+t+z in h: vus.add(n); h=h.replace(a+t+z,a+k+z)
j=re.sub('\x03(\\d+)\x04',lambda m:G[int(m[1])],j); s=h+j
hors=sum(len(x) for x in FR[:9]); fin=sum(len(x) for x in FR[:11])
print('textes jamais utilisés dans la page :',[TEXTES[n] for n in range(len(TEXTES)) if n not in vus and not hors<=n<fin])
r=re.sub(r'<style>.*?</style>|/\*garde\*/.*?/\*fin\*/|/\*.*?\*/|(?<=[ ;])// [^\n]*','',s,flags=re.S)
print('textes sans traduction :',[x for x in re.findall(r'"((?:[^"\\\n]|\\.)*)"',r[r.index('<script>'):])+re.findall(r'>([^<>\x01]+)<',r[:r.index('<script>')]) if re.search(r'[éèàêçùîôœ’«»]|[A-Za-z]{3,} [a-z]{2,} [a-z]{2,}',x) and not re.search(r'[#.{][\w-]+[ ,{>]',x)][:20])
s=s.replace('/*garde*/','').replace('/*fin*/','').replace('@@LANGUES@@',','.join(L)).replace('@@L@@','\x01L\x02').replace('@@DIR@@','\x01D\x02').replace('@@ICONE@@',b('/tmp/icone.png')).replace('@@POLICES@@','\n'.join(P))
open('/home/claude/src/page.html','w',encoding='utf-8').write(s)
open('/home/claude/src/langues.txt','w',encoding='utf-8',newline='').write(''.join('@'+c+'\n'+'\n'.join(l)+'\n' for c,l in L.items()))
# le gardien : seulement ses messages dans Discord
a=hors; m=len(FR[9]); open('/home/claude/gardien/src/langues.js','w',encoding='utf-8').write('// Fabriqué par outils/page.py à partir de langues/*.txt : les messages du bot dans Discord.\nexport const LANGUES = {\n'+''.join(f'  {json.dumps(c)}: {json.dumps(l[a:a+m],ensure_ascii=False)},\n' for c,l in L.items())+'};\n')
print(len(L),'langues, page',len(s)//1024,'Ko')
