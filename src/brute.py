N,K=20000,16
spf=[0]*(N+K+2)
for i in range(2,len(spf)):
    if not spf[i]:
        for j in range(i,len(spf),i): spf[j]=spf[j] or i
def ps(m):
    s=set()
    while m>1: p=spf[m]; s.add(p); m//=p
    return s
P=[ps(m) if m>1 else set() for m in range(len(spf))]
D={}
for n in range(0,N+1):
    u=set()
    for k in range(1,K+1):
        u|=P[n+k]
        if k>=3: D.setdefault(frozenset(u),[]).append((n,k))
out=set()
for v in D.values():
    for n1,k1 in v:
        for n2,k2 in v:
            if k1>=k2 and n2>=n1+k1: out.add((k1,n1,k2,n2))
C=set()
for l in open('b.txt'):
    a=tuple(map(int,l.split())); C.add(a)
print(len(out),len(C),out==C)
