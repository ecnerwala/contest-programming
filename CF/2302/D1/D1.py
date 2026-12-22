import sys
inputs = map(int, sys.stdin.read().split())
read_int = lambda: next(inputs)
for _ in range(read_int()):
    n = read_int()
    a = [read_int() for _ in range(n)]
    b = [read_int() for _ in range(n-2)]
