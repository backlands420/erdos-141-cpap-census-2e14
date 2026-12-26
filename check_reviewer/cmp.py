import sys
bad=[]
for k in map(int,sys.argv[1:]):
    A=open('mine_%06d.txt'%k).read(); B=open('/root/w/pg3/run/w%06d.txt'%k).read()
    if A!=B: bad.append(k)
print('compared',len(sys.argv)-1,'mismatch',bad)
