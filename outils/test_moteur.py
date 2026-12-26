import subprocess,struct,wave,time,sys
p=subprocess.Popen(['./moteur_lin','model_dl/ggml-small-test.bin','cpu'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=open('moteur.log','w'))
t=time.time(); print(p.stdout.readline(), round(time.time()-t,1))
der=0
for i,n in enumerate(['fr1','en1','fr2','fr3','jfk']):
    for voc in (b'',"Claude Code, GitHub, Supabase, interface, bug".encode()):
        w=wave.open(f'voix/{n}.wav'); d=w.readframes(w.getnframes()); t=time.time()
        p.stdin.write(struct.pack('<IIII',i,der<<8,len(voc),len(d)//2)+voc+d); p.stdin.flush(); print(n,round(len(d)/32000,1),'s |',round(time.time()-t+0,1),p.stdout.readline().decode().strip(),round(time.time()-t,1))
import os
d=bytes(32000*3); p.stdin.write(struct.pack('<IIII',9,0,0,len(d)//2)+d); p.stdin.flush(); print('silence',p.stdout.readline().decode())
