#!/usr/bin/env python3
"""Exact fixed-k-core layer refill scan for A(21,4,7), k in 2..5.
Candidates contain core F; tails have size r=7-k over 21-k remaining points. Two candidates conflict iff
their tails share q=6-k points, exactly represented by one packing row per q-subset.
usage: layer_scan_generic.py code outfileprefix k maxscan node_limit [start] [minlayer]
"""
import sys,itertools,time
from collections import Counter
import numpy as np
from scipy.optimize import milp,LinearConstraint,Bounds
from scipy.sparse import lil_matrix
codefile,outfileprefix=sys.argv[1:3];k=int(sys.argv[3]);maxscan=int(sys.argv[4]);nodelim=int(sys.argv[5]);start=int(sys.argv[6]) if len(sys.argv)>6 else 0;minlayer=int(sys.argv[7]) if len(sys.argv)>7 else 0;ascending=(len(sys.argv)>8 and int(sys.argv[8])!=0)
def load(f):return [l.strip() for l in open(f) if l.strip() and not l.startswith('#')]
def bits(s):return sum(1<<i for i,c in enumerate(s) if c=='1')
def word(x):return ''.join('1' if (x>>i)&1 else '0' for i in range(21))
code=sorted(bits(r) for r in load(codefile));M=len(code);r=7-k;q=6-k
owner={}
for bi,x in enumerate(code):
 ones=[i for i in range(21) if x>>i&1]
 for z in itertools.combinations(ones,6):owner[z]=bi
lc=Counter()
for x in code:
 ones=[i for i in range(21) if x>>i&1]
 for z in itertools.combinations(ones,k):lc[z]+=1
cores=sorted(lc,key=lambda z:(-lc[z],z));
if ascending:cores=list(reversed(cores))
print('M',M,'k',k,'r',r,'q',q,'cores',len(cores),'layermax',max(lc.values()),'scan',maxscan,'start',start,flush=True)
def build(F):
 fm=sum(1<<i for i in F);rest=[i for i in range(21) if i not in F]
 valid=[];layer=[]
 for tail in itertools.combinations(rest,r):
  x=fm+sum(1<<i for i in tail);ok=True
  ones=sorted(list(F)+list(tail))
  for z in itertools.combinations(ones,6):
   b=owner.get(z)
   if b is not None and (code[b]&fm)!=fm:ok=False;break
  if ok:
   if x in code:layer.append(len(valid))
   valid.append((tail,x))
 return fm,rest,valid,layer

def solve(F):
 fm,rest,valid,layer=build(F)
 if len(layer)<minlayer:return None
 nv=len(valid);subs=list(itertools.combinations(rest,q));si={z:i for i,z in enumerate(subs)};m=len(subs)
 A=lil_matrix((m,nv),dtype=np.float64)
 for j,(tail,x) in enumerate(valid):
  for z in itertools.combinations(tail,q):A[si[z],j]=1
 res=milp(-np.ones(nv),integrality=np.ones(nv),bounds=Bounds(0,1),constraints=LinearConstraint(A.tocsr(),np.zeros(m),np.ones(m)),options={'node_limit':nodelim,'mip_rel_gap':0,'presolve':True})
 alpha=None;sel=[]
 if res.x is not None:sel=[j for j,v in enumerate(res.x) if v>0.5];alpha=len(sel)
 return fm,rest,valid,layer,alpha,res.status,getattr(res,'mip_node_count',-1),getattr(res,'mip_dual_bound',None),sel
log=open(outfileprefix+'.scanlog','a');found=[];scanned=0
for ci in range(start,min(len(cores),start+maxscan)):
 F=cores[ci];t=time.time();z=solve(F)
 if z is None:continue
 fm,rest,valid,layer,alpha,status,nodes,bound,sel=z;scanned+=1
 print('core',ci,F,'valid',len(valid),'layer',len(layer),'alpha',alpha,'status',status,'nodes',nodes,'time',round(time.time()-t,3),flush=True)
 log.write('%d\t%s\t%d\t%d\t%s\t%s\t%s\t%s\n'%(ci,','.join(map(str,F)),len(valid),len(layer),alpha,status,nodes,bound));log.flush()
 if alpha is not None and alpha>len(layer):
  out=set()
  for x in code:
   if (x&fm)!=fm:out.add(x)
  for j in sel:out.add(valid[j][1])
  path='%s.core%d.alpha%d-layer%d.txt'%(outfileprefix,ci,alpha,len(layer))
  with open(path,'w') as f:
   f.write('# layer%d exact refill core %s layer %d alpha %d\n'%(k,F,len(layer),alpha))
   for x in sorted(out):f.write(word(x)+'\n')
  print('POSITIVE core',ci,'size',len(out),'file',path,flush=True);found.append(path)
print('RESULT scanned',scanned,'found',len(found),found[:10],flush=True)
