# Numerical constants of Proposition 4.2 (requires mpmath)
from mpmath import mp, mpf, log, findroot, nsum, inf
mp.dps = 30
lg = lambda x: log(x, 2)
lam = 1/lg(mpf(9)/8)
c2 = findroot(lambda w: w - lg(1 + 3*w), 3.5)
q = nsum(lambda k: 2**(-k)*lg(1 + c2*4**k), [1, inf])
t = findroot(lambda t: t - q - lg(1 + 8*t), 12)
y = findroot(lambda y: y - 2*lg(1 + 5*y), 12)
K = 3*lam + 2
print('lambda', lam, 'K*', K, 'c2', c2, 'q*', q, 'tau*', t, 'y*', y)
print('C0 =', K*q + 2*t + y - 2, ' conditional (2*lam+2):', (2*lam + 2)*q + 2*t + y - 2)
