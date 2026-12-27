import base64
from PIL import Image, ImageDraw
b=lambda p:base64.b64encode(open(p,'rb').read()).decode()
F='/tmp/f/fontsource-variable-'
# icône : deux voix, l'une surlignée
S=1024; im=Image.new('RGBA',(S,S),(0,0,0,0)); d=ImageDraw.Draw(im); d.rounded_rectangle((32,32,S-32,S-32),220,fill=(20,33,59,255))
for x,h,c in((210,150,0),(340,300,0),(470,210,0),(600,330,0),(730,170,0)):
    d.rounded_rectangle((x,500-h,x+84,500),42,fill=(255,225,74,255))
for x,h in((210,210),(340,140),(470,300),(600,180),(730,250)):
    d.rounded_rectangle((x,530,x+84,530+h),42,fill=(98,214,184,255))
im.resize((256,256),Image.LANCZOS).save('/home/claude/src/parlote.ico',sizes=[(16,16),(24,24),(32,32),(48,48),(64,64),(128,128),(256,256)])
im.resize((128,128),Image.LANCZOS).save('/tmp/icone.png')
s=open('/home/claude/src/page.src.html').read()
s=s.replace('@@ICONE@@',b('/tmp/icone.png')).replace('@@BRICOLAGE@@',b(F+'bricolage-grotesque-6.0.0/package/files/bricolage-grotesque-latin-wght-normal.woff2')).replace('@@LITERATA@@',b(F+'literata-6.0.0/package/files/literata-latin-wght-normal.woff2'))
s=s.replace('@@TRI@@',open('/home/claude/src/tri.js').read())
open('/home/claude/src/page.html','w').write(s); print(len(s))
import sys; sys.path.insert(0,'/home/claude/outils'); from anglais import anglais,reste
e=open('/home/claude/src/page.src.html').read(); e=anglais(e).replace('@@TRI@@',open('/home/claude/src/tri.en.js').read())
for x in reste(e): print('RESTE :',x[:200])
for k in ('ICONE','BRICOLAGE','LITERATA'):
    pass
e=e.replace('@@ICONE@@',b('/tmp/icone.png')).replace('@@BRICOLAGE@@',b(F+'bricolage-grotesque-6.0.0/package/files/bricolage-grotesque-latin-wght-normal.woff2')).replace('@@LITERATA@@',b(F+'literata-6.0.0/package/files/literata-latin-wght-normal.woff2'))
open('/home/claude/src/page.en.html','w').write(e); print('en',len(e))
