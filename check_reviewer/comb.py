import sys
R='/root/w/pg3/run/w%06d.txt'
tot=[0]*13; npi=0; six=[]; prev=[]; strad=[0]*13; errs=[]
for k in range(20000):
    L=open(R%k).read().split('\n')
    if L[-2:]!=['E','']: errs.append((k,'end'))
    h=L[0].split(); assert int(h[1])==k; npi+=int(h[4])
    F=[int(x) for x in L[1].split()[1:]]; La=[int(x) for x in L[2].split()[1:]]
    assert L[1][0]=='F' and L[2][0]=='L' and len(F)==12 and len(La)==12
    seen=set(); nx=0; w6=0
    for l in L[3:-2]:
        t=l.split()
        if t[0]=='W':
            j=int(t[1]); assert j not in seen; seen.add(j); tot[j]+=int(t[2])
            if j==6: w6=int(t[2])
        elif t[0]=='X': six.append((int(t[1]),int(t[2]))); nx+=1
        else: errs.append((k,l))
    if nx!=w6: errs.append((k,'X!=W6',nx,w6))
    if prev:
        s=prev+F   # windows ending in this chunk, starting in previous
        for end in range(12,len(s)):
            d=s[end]-s[end-1]; n=2
            i=end-1
            while i>0 and s[i]-s[i-1]==d: i-=1; n+=1
            for j in range(3,n+1):
                st=end-j+1
                if st<12:
                    tot[j]+=1; strad[j]+=1
                    if j==6: six.append((s[st],d))
            assert not(i==0 and n>=12)
    prev=La
six.sort()
ref=[tuple(map(int,l.split())) for l in open('/root/w/pg3/post/cpap6_list.txt')]
print('pi',npi); print('tot',{j:tot[j] for j in range(3,13) if tot[j]}); print('straddle',{j:strad[j] for j in range(3,13) if strad[j]})
print('list equal',six==ref,len(six),len(ref),'dups',len(six)-len(set(six)),'errs',errs[:10],len(errs))
from collections import Counter
print('d',sorted(Counter(d for _,d in ref).items()))
f90=next(x for x in ref if x[1]==90) if any(d==90 for _,d in ref) else None
print('first90',f90,f90 and f90[0]//10**10)
