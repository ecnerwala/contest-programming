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
        C[i+1] = C[i] + B[i]
    for i in range()
