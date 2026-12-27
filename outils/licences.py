# Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
# LICENCES : THIRD-PARTY-LICENSES.md, à partir des composants réellement liés dans Parlote.exe
import json,subprocess,os,re
B='/home/claude/bot'; SP='/tmp/spdx/package/licenses/'
m=json.loads(subprocess.check_output(['cargo','metadata','--format-version','1','--offline','--filter-platform','x86_64-pc-windows-gnu'],cwd=B))
P={p['id']:p for p in m['packages']}; N={n['id']:n for n in m['resolve']['nodes']}; root=m['resolve']['root']; vus=set(); f=[root]
while f:
    i=f.pop()
    if i in vus: continue
    vus.add(i); f+=[d['pkg'] for d in N[i]['deps'] if any(k['kind'] is None for k in d['dep_kinds'])]
L=sorted((P[i] for i in vus if i!=root),key=lambda p:(p['name'],p['version']))
def choix(l): # pour un double choix, la licence la plus simple
    l=l.replace('/',' OR ').replace('  ',' ')
    if 'AND' in l: return l
    o=[x.strip(' ()') for x in l.split(' OR ')]
    for k in ('MIT','ISC','Zlib','Apache-2.0'):
        if k in o: return k
    return o[0]
fichiers=lambda d:[os.path.join(d,x) for x in sorted(os.listdir(d)) if re.match(r'(?i)(licen[cs]e|copying|notice|copyright|unlicense)',x) and os.path.isfile(os.path.join(d,x))]
lire=lambda p:open(p,errors='replace').read().replace('\r','').strip()
norm=lambda t:re.sub(r'\W+',' ',re.sub(r'(?im)^.*copyright.*$|^.*all rights reserved.*$','',t)).strip().lower()
droits=lambda t:[re.sub(r'\s+',' ',x.strip(' */#')) for x in re.findall(r'(?im)^\W*(copyright\s+(?:\(c\)|©|\d|the|20|19).*)$',t) if not re.search(r'(?i)copyright (owner|holder|notice|license|law|and|statement|\[|\{)|yyyy|name of copyright',x)]
T=[]; textes={}; notices=[]
for p in L:
    d=os.path.dirname(p['manifest_path']); c=choix(p['license']); cp=[]; F=[(x,lire(x)) for x in fichiers(d)]
    for x,t in F:
        for y in droits(t):
            if y not in cp: cp.append(y)
        n=os.path.basename(x).upper()
        if n.startswith('NOTICE'): notices.append((p['name'],t))
        elif c not in ('MIT','Apache-2.0','ISC','MPL-2.0') and len(t)>200 and not ('APACHE' in n and 'AND' in c and 'Apache' not in c):
            k=norm(t); textes.setdefault(k,[t,[]])[1].append(p['name'])
    if not cp and p['authors']: cp=['by '+', '.join(re.sub(r'\s*<[^>]*>','',a) for a in p['authors'])]
    T.append(f"| [{p['name']}](https://crates.io/crates/{p['name']}/{p['version']}) {p['version']} | {c} | {'; '.join(cp[:4]).replace('|','/')[:300] or 'the '+p['name']+' authors'} |")
vieux=open('/home/claude/github/parlote/LICENCES-TIERS.md').read() if os.path.exists('/home/claude/github/parlote/LICENCES-TIERS.md') else subprocess.check_output(['git','show','HEAD:LICENCES-TIERS.md'],cwd='/home/claude/parlote',text=True)
mit=vieux[vieux.index('## Licence MIT'):vieux.index('## SIL Open')].replace('## Licence MIT','## MIT License'); ofl=vieux[vieux.index('## SIL Open'):].strip()
std=lambda k:json.load(open(SP+k+'.json'))['licenseText'].strip()
o=f'''# Third-party licenses

`Parlote.exe` contains the components below. Each one keeps its own license.

| Component | Role | License |
|---|---|---|
| [whisper.cpp and ggml](https://github.com/ggml-org/whisper.cpp) | Transcription | MIT, Copyright (c) 2023-2026 The ggml authors |
| [Silero VAD](https://github.com/snakers4/silero-vad) | Speech detection | MIT, Copyright (c) 2020-present Silero Team |
| [cpp-httplib](https://github.com/yhirose/cpp-httplib) | Local server for the window | MIT, Copyright (c) 2025 Yuji Hirose |
| [JSON for Modern C++](https://github.com/nlohmann/json) | Reading data | MIT, Copyright (c) 2013-2022 Niels Lohmann |
| [Bricolage Grotesque](https://github.com/ateliertriay/bricolage) | Interface font | SIL OFL 1.1, Copyright 2022 The Bricolage Grotesque Project Authors |
| [Literata](https://github.com/googlefonts/literata) | Text font | SIL OFL 1.1, Copyright 2017 The Literata Project Authors |
| [serenity](https://github.com/serenity-rs/serenity), [songbird](https://github.com/serenity-rs/songbird), [davey](https://github.com/Snazzah/davey) and {len(L)-3} other Rust crates | Discord bot | See [Discord bot](#discord-bot) |
| [Opus](https://opus-codec.org) | Decoding Discord audio | BSD 3-Clause, see [Other license texts](#other-license-texts) |

OpenAI's [Whisper](https://github.com/openai/whisper) model (MIT) is not in the app: it is downloaded on first launch.
The app is compiled with MinGW-w64, GCC and Rust, whose runtime libraries are included.

`songbird` is a modified copy. Its source, with the changes, is in [bot/songbird](bot/songbird). The crates under MPL-2.0 are not modified: their source is available from the links in the table.

## Discord bot

| Crate | License | Copyright |
|---|---|---|
'''+'\n'.join(T)+'\n\n'+mit+'\n## ISC License\n\n```\n'+std('ISC')+'\n```\n\n## Apache License 2.0\n\n```\n'+std('Apache-2.0')+'\n```\n\n## Mozilla Public License 2.0\n\n```\n'+std('MPL-2.0')+'\n```\n\n'
if notices: o+='## Notices\n\n'+'\n\n'.join(f'**{n}**\n\n```\n{t}\n```' for n,t in notices)+'\n\n'
import glob; o+='## Other license texts\n\n**Opus**\n\n```\n'+lire(glob.glob(os.path.expanduser('~/.cargo/registry/src/*/libopus_sys-0.3.3/opus/COPYING'))[0])+'\n```\n\n'+'\n\n'.join(f"**{', '.join(dict.fromkeys(n))}**\n\n```\n{t}\n```" for t,n in textes.values())+'\n\n'+ofl+'\n'
open('/home/claude/parlote/THIRD-PARTY-LICENSES.md','w').write(o); print(len(L),'composants,',len(textes),'textes à part,',len(notices),'notices,',len(o)//1024,'Ko'); print([ (list(dict.fromkeys(n))[:5],t[:60]) for t,n in textes.values()])
