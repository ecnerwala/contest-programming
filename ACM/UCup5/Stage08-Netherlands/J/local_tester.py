# Usage: python tester.py n a b ./solution
# Usage: python tester.py n a b python solution.py
# Usage: python tester.py n a b java -cp . Main

# Example: python tester.py 100 1 2 ./solution

# This testing tool only provides random segments. It is not representative of the actual tests.

import random
import subprocess
import sys


def main():
    if len(sys.argv) < 4:
        print(f"usage: {sys.argv[0]} n a b program [args...]")
        return 1

    n = int(sys.argv[1])
    a = int(sys.argv[2])
    b = int(sys.argv[3])
    program = sys.argv[4:]

    if not program:
        print("missing contestant program")
        return 1

    arr = [0] * n
    operations = 0

    p = subprocess.Popen(
        program,
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        text=True,
        bufsize=1,
    )

    try:
        print(n, a, b, file=p.stdin, flush=True)

        while not all(arr):
            l = random.randint(1, n)
            r = random.randint(l, n)
            length = r - l + 1

            print(l, r, file=p.stdin, flush=True)

            values = p.stdout.readline().split()

            if len(values) != length:
                raise AssertionError(
                    f"expected {length} values, got {len(values)}"
                )

            values = list(map(int, values))

            if any(x not in (0, 1) for x in values):
                raise AssertionError("contestant returned something other than 0/1")

            arr[l - 1:r] = values

            ones = sum(values)

            if ones * b <= length * a:
                raise AssertionError(
                    f"invalid segment [{l}, {r}]: "
                    f"{ones}/{length} is not greater than {a}/{b}"
                )

            operations += 1

        p.stdin.close()
        p.wait()

        if operations * b < (b * n - a * n):
            raise AssertionError(
                f"too few operations: {operations} < {(1 - a / b) * n}"
            )

        print(f"Accepted ({operations} operations)")
        return 0

    except (AssertionError, BrokenPipeError) as e:
        print(f"Wrong answer: {e}")
        p.kill()
        p.wait()
        return 1


if __name__ == "__main__":
    sys.exit(main())