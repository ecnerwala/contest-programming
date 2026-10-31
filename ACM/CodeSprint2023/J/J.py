import io,os
from fractions import Fraction
input = io.BytesIO(os.read(0,os.fstat(0).st_size)).readline

N = int(input())
pts = []
for i in range(N):
    x, y = map(int, input().split())
    pts.append((Fraction(x*x, y), -Fraction(x, y)))
pts.sort()

ans = 10**20
for i in range(N-1):
    (ay, ax), (by, bx) = pts[i], pts[i+1]
    ax = -ax
    bx = -bx
    if ay < by and ax < bx:
        ans = min(ans, (by - ay) / (bx - ax))

print(float(ans))
