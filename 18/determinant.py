"""Direct oracle: signs, numerical determinants, and polynomial interpolation."""
from itertools import product
from subprocess import check_output
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys
from test import P, small


def det(matrix):
    m = [row[:] for row in matrix]
    n = len(m)
    d = 1
    for i in range(n):
        k = next((j for j in range(i, n) if m[j][i] % P), None)
        if k is None:
            return 0
        if k != i:
            m[k], m[i] = m[i], m[k]
            d = -d
        d = d*m[i][i] % P
        inv = pow(m[i][i], -1, P)
        for j in range(i+1, n):
            a = inv*m[j][i] % P
            for k in range(i+1, n):
                m[j][k] = (m[j][k]-a*m[i][k]) % P
    return d


def coefficient_matrix(n):
    # Coefficient of t^4 in each Lagrange basis polynomial on 0..2n.
    for x in range(2*n+1):
        c = [1, 0, 0, 0, 0]
        den = 1
        for y in range(2*n+1):
            if x != y:
                c = [(a-y*b) % P for a, b in zip([0]+c, c)]
                den = den*(x-y) % P
        yield x, c[4]*pow(den, -1, P) % P


def direct(w, trees):
    n = len(w)-1
    lap = []
    for p, a in trees:
        L = [[0]*n for _ in range(n)]
        for i in range(2, n+1):
            u, v = i-1, p[i]-1
            L[u][u] += a[i]
            L[v][v] += a[i]
            L[u][v] -= a[i]
            L[v][u] -= a[i]
        lap.append(L)
    ans = 0
    for x, c in coefficient_matrix(n):
        for signs in product((-1, 1), repeat=n):
            z = c
            for t in range(2):
                mat = [row[:] for row in lap[t]]
                for i, s in enumerate(signs):
                    mat[i][i] += s*x*(1 if t else w[i+1])
                z = z*det(mat) % P
            ans += z
    return ans*pow(2, -n, P) % P


def solve(data):
    it = iter(map(int, data.split()))
    n, q = next(it), next(it)
    w = [0]+[next(it) for _ in range(n)]
    trees = []
    for _ in range(2):
        p, a = [0, 0], [0, 0]
        for i in range(2, n+1):
            p.append(next(it))
            a.append(next(it))
        trees.append((p, a))
    for _ in range(q):
        t, i, x = next(it), next(it), next(it)
        if t:
            trees[t-1][1][i] = x
        else:
            w[i] = x
        yield direct(w, trees)


if __name__ == "__main__":
    with TemporaryDirectory() as tmp:
        exe = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else Path(tmp)/"std.exe"
        if len(sys.argv) == 1:
            subprocess.run(["g++", "-O2", "-std=c++17", Path(__file__).with_name("std.cpp"),
                            "-o", exe], check=True)
        count = 0
        for seed in range(100):
            data, expected = small(seed)
            if int(data.split()[0]) > 5:
                continue
            got = list(map(int, check_output([exe], input=data).split()))
            assert got == expected == list(solve(data)), seed
            count += 1
            if count == 10:
                break
        print(count, "determinant cases OK")
