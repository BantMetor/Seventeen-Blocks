"""Python 3.10+. Generate cases or compare the C++ solution against independent oracles."""
from pathlib import Path
from random import Random
from subprocess import check_output, run
from tempfile import TemporaryDirectory
import argparse
import time

P = 998244353
N = 30000


def encode(w, trees, ops):
    lines = [f"{len(w)-1} {len(ops)}", " ".join(map(str, w[1:]))]
    for p, a in trees:
        lines.extend(f"{p[i]} {a[i]}" for i in range(2, len(w)))
    lines.extend(f"{t} {i} {x}" for t, i, x in ops)
    return ("\n".join(lines)+"\n").encode()


def cuts(p, a):
    # Remove exactly one edge. Multiply all retained weights without division.
    n = len(a)-1
    out = [[0]*(n+1) for _ in a]
    for e in range(2, n+1):
        side = [False]*(n+1)
        v = 1
        for i in range(2, n+1):
            side[i] = i == e or side[p[i]]
            if i != e:
                v = v*a[i] % P
        for i in range(1, n+1):
            for j in range(1, i):
                if side[i] != side[j]:
                    out[i][j] += v
    return out


def brute(w, trees, ops):
    n = len(w)-1
    ans = []
    for t, i, x in ops:
        if t == 0:
            w[i] = x
        else:
            trees[t-1][1][i] = x
        a, b = [cuts(*tree) for tree in trees]
        ans.append(sum(w[i]*w[j]*a[i][j]*b[i][j]
                       for i in range(1, n+1) for j in range(1, i)) % P)
    return ans


def small(seed):
    if seed == 0:
        w = [0, 1, 2, 3]
        trees = [([0, 0, 1, 2], [0, 0, 2, 3]), ([0, 0, 1, 1], [0, 0, 5, 7])]
        ops = [(0, 1, 1), (1, 2, 0), (1, 3, 0), (1, 2, 4), (2, 3, 0), (0, 3, 0)]
    else:
        rng = Random(seed)
        n = rng.randint(2, 13)
        def value():
            return rng.choice([1, 2, P-1, rng.randrange(P)])
        w = [0]+[value() for _ in range(n)]
        trees = []
        for j in range(2):
            p = [0, 0]+[i-1 if seed % 7 == j else 1 if seed % 11 == j
                       else rng.randrange(1, i) for i in range(2, n+1)]
            trees.append((p, [0, 0]+[value() for _ in range(n-1)]))
        ops = []
        if n >= 3 and seed % 3 == 0:
            trees[0][1][2] = trees[0][1][3] = 0
        for step in range(72):
            t = rng.randrange(3) if step < 48 else seed % 3
            i = rng.randint(1 if not t else 2, n)
            x = 0 if seed % 2 and rng.randrange(7) == 0 else value()
            ops.append((t, i, x))
    return encode(w, trees, ops), brute(w, trees, ops)


def large(seed, chain):
    rng = Random(seed)
    n = N
    w = [0]+[rng.randrange(1, P) for _ in range(n)]
    if chain:
        w[2:n] = [0]*(n-2)
    trees = []
    for _ in range(2):
        p = [0, 0]+[i-1 if chain else rng.randrange(1, i) for i in range(2, n+1)]
        trees.append((p, [0, 0]+[1 if chain else rng.randrange(1, P) for i in range(n-1)]))
    ops, ans = [], []
    # In each chain at most one edge differs from 1. For the endpoint pair
    # deleting that edge contributes 1, each other deletion contributes x.
    exceptional = [1, 1]
    endpoints = [w[1], w[n]]
    for j in range(n):
        t = j % 3
        i = rng.randint(1 if t == 0 else 2, n)
        x = rng.randrange(1, P)
        if chain:
            if t:
                i = n//2+t
                x = 0 if j % 13 == 0 else x
                exceptional[t-1] = x
            else:
                i = 1 if j % 2 else n
                endpoints[int(i == n)] = x
            a, b = exceptional
            ans.append(endpoints[0]*endpoints[1]*(1+(n-2)*a)*(1+(n-2)*b) % P)
        ops.append((t, i, x))
    return encode(w, trees, ops), ans


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--rounds", type=int, default=200)
    ap.add_argument("--exe", type=Path)
    ap.add_argument("--stress", type=int)
    ap.add_argument("--emit", choices=["sample", "random", "chain"])
    args = ap.parse_args()
    if args.emit:
        data, ref = small(0) if args.emit == "sample" else large(
            args.stress if args.stress is not None else 17, args.emit == "chain")
        Path(args.emit+".in").write_bytes(data)
        if ref:
            Path(args.emit+".out").write_text("".join(f"{x}\n" for x in ref))
    else:
        with TemporaryDirectory() as d:
            exe = args.exe.resolve() if args.exe else Path(d)/"final.exe"
            if not args.exe:
                run(["g++", "-std=c++17", "-O2", Path(__file__).with_name("std.cpp"),
                     "-o", exe], check=True)
            for seed in range(args.rounds+1):
                data, ref = small(seed)
                got = list(map(int, check_output([exe], input=data).split()))
                if got != ref:
                    raise ValueError((seed, data, got, ref))
            print(args.rounds+1, "small OK", flush=True)
            if args.stress is not None:
                for chain in (False, True):
                    data, ref = large(args.stress, chain)
                    start = time.perf_counter()
                    got = list(map(int, check_output([exe], input=data).split()))
                    assert len(got) == N and (not chain or got == ref)
                    print("chain" if chain else "random", round(time.perf_counter()-start, 3),
                          "s", sum(got) % P, flush=True)
