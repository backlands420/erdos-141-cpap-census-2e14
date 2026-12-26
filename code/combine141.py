#!/usr/bin/env python3
"""CPAP-k census from w-chunk files of pg3 (windows of k consecutive primes in AP, counted at the last term).
Usage: combine141.py DIR [KMAX]. Prints rows at x = 10^j, 2*10^j, 3*10^j, 5*10^j; writes cpap6_list.txt (start d)."""
import sys, os
d=sys.argv[1]; KMAX=int(sys.argv[2]) if len(sys.argv)>2 else 10**9
W=[0]*13; prev=[]; k=0; npi=0; six=open('cpap6_list.txt','w'); n6=0
marks={c*10**j for j in range(10,16) for c in (1,2,3,5)}
while k<KMAX:
    fn=os.path.join(d,'w%06d.txt'%k)
    if not os.path.exists(fn): break
    L=open(fn).read().split('\n')
    if 'E' not in L: break
    K=L[0].split(); a,b,cnt=map(int,K[2:5])
    F=list(map(int,L[1].split()[1:])); La=list(map(int,L[2].split()[1:]))
    seq=prev+F; m=len(prev); X=[]
    for j in range(3,12):
        for s in range(max(0,m-j+1), m):
            w=seq[s:s+j]
            if len(w)<j: break
            gs={w[i+1]-w[i] for i in range(j-1)}
            if len(gs)==1:
                W[j]+=1
                if j==6: X.append((w[0],w[1]-w[0]))
    for l in L[3:]:
        t=l.split()
        if not t: continue
        if t[0]=='W': W[int(t[1])]+=int(t[2])
        elif t[0]=='X': X.append((int(t[1]),int(t[2])))
    for s,g in sorted(X): six.write('%d %d\n'%(s,g)); n6+=1
    assert n6==W[6]
    npi+=cnt; prev=La; k+=1
    if b in marks: print('X',b,'pi',npi,' '.join('cpap%d=%d'%(j,W[j]) for j in range(3,12) if W[j]))
print('END x',k*10**10,'pi',npi,' '.join('cpap%d=%d'%(j,W[j]) for j in range(3,12) if W[j]))
