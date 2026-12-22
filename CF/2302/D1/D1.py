import sys
inputs = map(int, sys.stdin.read().split())
read_int = lambda: next(inputs)
for _ in range(read_int()):
    n = read_int()
    A = [read_int() for _ in range(n)]
    B = [read_int() for _ in range(n-2)]
    C = [0 for _ in range(n-1)]
    for i in range(n-2):
        C[i+1] = C[i] + B[i]
    D = [0 for _ in range(n)]
    for i in range(n-1):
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
    v0 -= 

    totA = 0
    totA2 = 0
    for a in A:
        totA += a
        totA2 += a * a

