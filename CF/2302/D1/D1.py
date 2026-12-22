import sys
import math
inputs = map(int, sys.stdin.read().split())
read_int = lambda: next(inputs)

def solve(N, A, B):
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

    print(D, v0, v1, v2, file=sys.stderr)

    totA = 0
    totA2 = 0
    for a in A:
        totA += a
        totA2 += a * a

    v0 -= totA2 * N - totA * totA
    print(D, v0, v1, v2, file=sys.stderr)

    disc = v1 * v1 - v0 * v2
    if disc < 0:
        return [-1]
    rt = math.isqrt(disc)
    print(disc, rt, file=sys.stderr)
    if rt * rt != disc:
        return [-1]

    for y in [rt, -rt]:
        assert y * y == disc
        y -= v1
        if y % v2 != 0:
            continue
        y //= v2
        assert v0 + 2 * v1 * y + v2 * y * y == 0
        x = min(A) - min((d + i * y for i, d in enumerate(D)))
        cnd = [d + x + i * y for i, d in enumerate(D)]
        print(cnd, file=sys.stderr)
        if sorted(cnd) != sorted(A):
            continue
        return cnd
    return [-1]

for _ in range(read_int()):
    N = read_int()
    A = [read_int() for _ in range(N)]
    B = [read_int() for _ in range(N-2)]
    res = solve(N, A, B)
    print(*res, flush=False)
