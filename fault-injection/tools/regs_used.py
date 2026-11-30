"""Print the registers a function uses in an objdump disassembly.
   python3 regs_used.py file.dis [function]   (default function: mlp_forward)"""
import re,sys,collections
txt=open(sys.argv[1]).read()
FN=sys.argv[2] if len(sys.argv)>2 else 'mlp_forward'
i=txt.index('<'+FN+'>:'); rest=txt[i:]; nxt=re.search(r'\n[0-9a-f]+ <(?!\.L)[^>]+>:',rest[10:]); body=rest[:nxt.start()+10] if nxt else rest
names=['zero','ra','sp','gp','tp','t0','t1','t2','s0','s1','a0','a1','a2','a3','a4','a5','a6','a7','s2','s3','s4','s5','s6','s7','s8','s9','s10','s11','t3','t4','t5','t6']
cnt=collections.Counter()
n=0
for line in body.splitlines():
    parts=line.split('\t')
    if len(parts)<4: continue
    n+=1
    for r in re.findall(r'\b(zero|ra|sp|gp|tp|t[0-6]|s[0-9]|s1[01]|a[0-7]|fp)\b',parts[3]):
        cnt['s0' if r=='fp' else r]+=1
used=[r for r in names if cnt[r]]
print(f"{FN}: {n} instructions, {len(used)} registers used:", ' '.join(f"{r}({cnt[r]})" for r in used))
