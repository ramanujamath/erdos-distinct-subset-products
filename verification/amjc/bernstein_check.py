# Exact check of Table 3 (largest Bernstein coefficients) for the allocation of Table 2
from fractions import Fraction as F
from math import comb
T=[["30+","22-","46-","29+","31+","20-","28+","20+"],["35+","14-","60+","36+","39+","15-","32+","16-"],
["48-","7-","59+","8-","8+","49-","43+","46+"],["38-","13-","55+","18-","19-","27+","40+","26+"],
["33+","16+","55-","24+","26-","24-","34+","23-"],["41+","10-","53-","11-","12-","42+","44+","38+"],
["53+","4+","59-","63-","64-","2+","58-","3+"],["50+","1-","61+","5+","2-","56+","49+","52-"]]
E=[(2,5,7),(2,6,8),(1,5,6),(2,3,8),(5,7,8),(2,4,5),(4,6,7),(4,6,8),(1,2,7),(1,4,8)]
lin=lambda s:(int(s[:-1]),1 if s[-1]=='+' else -1)
def mul(p,q):
    r=[0]*(len(p)+len(q)-1)
    for i,a in enumerate(p):
        for j,b in enumerate(q): r[i+j]+=a*b
    return r
rng=sorted((min(a,a+b),max(a,a+b)) for row in T for a,b in map(lin,row))
assert rng==[(i,i+1) for i in range(64)]
rowmax=[]
for row in T:
    best=0
    for e in E:
        P=[1]
        for i in e: P=mul(P,list(lin(row[i-1])))
        best=max(best,max(sum(F(comb(j,l),comb(3,l))*P[l] for l in range(j+1)) for j in range(4)))
    rowmax.append(best)
print(rowmax,'M =',max(rowmax))
