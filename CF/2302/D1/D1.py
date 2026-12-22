import sys
import math
inputs = map(int, sys.stdin.read().split())
read_int = lambda: next(inputs)
for _ in range(read_int()):
    N = read_int()
    A = [read_int() for _ in range(N)]
    B = [read_int() for _ in range(N-2)]
    C = [0 for _ in range(N-1)]
    for i in range(N-2):
        C[i+1] = C[i] + B[i]
    D = [0 for _ in range(N)]
    for i in range(N-1):
        D[i+1] = D[i] + C[i]

    v0, v1, v2 = 0, 0, 0
    totD, totI = 0, 0
    for i, d in enumerate(D):
        v0 += d * d
        v1 += d * i
        v2 += i * i
        totD += d
        totI += i
    v0 *= N
    v1 *= N
    v2 *= N
    v0 -= totD * totD
    v1 -= totD * totI
    v2 -= totI * totI

    totA = 0
    totA2 = 0
    for a in A:
        totA += a
        totA2 += a * a

    v0 -= totA2 * N - totA

    disc = v1 * v1 - v0 * v2
    if disc < 0:
        print(-1, flush=False)
        continue
    rt = math.isqrt(disc)
    if rt * rt != disc:
        print(-1, flush=False)
        continue

    rt = (math.isqrt(dis) - v1) // v2
    if rt * rt * v2 + rt * v1 + v0 != 0:
        print(-1, flush=False)
        continue
    
