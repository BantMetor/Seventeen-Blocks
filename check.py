"""Run from the repository root. Python 3.10+ and g++."""
import argparse, random, subprocess, time, tempfile
from pathlib import Path
from itertools import combinations, product
from collections import Counter

names = ['', '最初', '第二', '第三', '第四', '第五', '第六', '第七', '第八', '第九', '第十', '十一', '十二', '十三', '十四', '十五', '十六', '十七']


def problem_id(key):
    if key in names:
        return names.index(key)
    return int(key)


limits = {3: 200000, 5: 60000, 8: 100000, 9: 80000, 12: 150000,
          15: 120000, 16: 100000, 17: 80000}
mask = (1 << 32) - 1


def case(t, seed, big=False):
    rng = random.Random(seed)
    pick = rng.randint
    sample = seed == 0 and not big
    n = limits[t] if big else 7 if sample else pick(1, 9 if t == 16 else (230 if t == 5 else 70))
    q = n if big else 7 if sample else 60
    e = n if big else 9 if sample else pick(1, 60)
    lines, out = [], []

    def emit(*args):
        lines.append(" ".join(map(str, args)))

    def interval(size=n):
        return sorted((pick(1, size), pick(1, size)))

    if t in (12, 16):
        emit(n, q, e)
    else:
        emit(n, q)
    if t in (3, 5, 8, 9, 15):
        lo, hi = {3: (0, 100000 if big else 8), 5: (-9, 9),
                  8: (1, min(n, 13) if big else max(1, n // 4)), 9: (1, n),
                  15: (0, 262143 if big else 31)}[t]
        a = [0] + [pick(lo, hi) for _ in range(n)]
        emit(*a[1:])
    if t in (9, 17):
        w = [0] + [pick(0, 9 if sample else mask) for _ in range(n)]
        emit(*w[1:])
    if t in (8, 17):
        par, dep = [0, 0], [0, 0]
        for i in range(2, n+1):
            p = i-1 if big and seed % 2 else pick(1, i-1)
            par.append(p)
            d = 1 if t == 8 else pick(0, 6 if sample else mask)
            dep.append(dep[p]+d)
            if t == 17:
                emit(p, d)
        if t == 8 and n > 1:
            emit(*par[2:])

        def path(i, j):
            nodes = []
            while i != j:
                if i < j:
                    i, j = j, i
                nodes.append(i)
                i = par[i]
            return nodes+[i]
    if t == 12:
        rows = [[] for _ in range(n+1)]
        for i in range(e):
            x = i+1 if big else pick(1, n)
            y = pick(1, n if big else min(n, 4))
            rows[x].append(y)
            emit(x, y)
    if t == 16:
        edges = []
        for i in range(e):
            x, y = pick(1, n), pick(1, n)
            b = (x ^ y) & 1 if big else pick(0, 1)
            edges.append((x, y, b))
            emit(x, y, b)
    for z in range(q):
        l, r = interval(e if t == 16 else n)
        if big and t in (3, 5, 9) and z % 3:
            l, r = pick(1, n//8), pick(7*n//8, n)
        op = 1 if z % 3 == 1 else 2
        if not sample and not big:
            op = pick(1, 2)
        if t == 3:
            x = pick(0, 8) if not big else (1 if op == 1 else pick(0, 100000))
            if sample:
                l,r,x = [(1,7,6),(1,7,2),(1,7,4),(1,7,0),(2,6,3),(1,7,4),(1,7,1)][z]
            emit(op, l, r, x)
            if not big:
                if op == 1:
                    for i in range(l, r+1):
                        if a[i] > x:
                            a[i] -= x
                else:
                    ids = [i for i in range(l, r+1) if a[i] == x]
                    out.append(sum((i-j)**2 for i, j in combinations(ids, 2)) & mask)
        elif t == 5:
            if op == 1:
                x = pick(-9, 9)
                emit(1, l, r, x)
                if not big:
                    for i in range(l, r+1):
                        a[i] += i*x
            else:
                emit(2, l, r)
                if not big:
                    out.append(max(a[j]-a[i] for i in range(l, r+1) for j in range(i, r+1)))
        elif t == 8:
            k = pick(1, n if big else 5)
            if not big:
                freq = Counter()
                for i, j in combinations(path(l, r), 2):
                    if a[i] == a[j]:
                        freq[a[i]] += 1+(dep[i]-dep[j])**2
                k = pick(1, sum(freq.values())+1)
                out.append(next((c for c in sorted(freq)
                                 if sum(freq[h] for h in freq if h <= c) >= k), 0))
            emit(l, r, k)
        elif t == 9:
            x = pick(1, n)
            if op == 1:
                emit(1, l, x)
                a[l] = x
            else:
                emit(2, l, r, x)
                if not big:
                    res = 0
                    for i in range(l, r+1):
                        bad = 0
                        for j in range(i, r+1):
                            bad += a[j] > x
                            if bad == 2:
                                res += w[i]*w[j]
                    out.append(res & mask)
        elif t == 12:
            x, y = pick(1, n), pick(1, n)
            if big:
                size = int(n**0.5)+2
                x = z+1
                y = z//size*size+1
                op = 1 if z < n*3//4 else 2
                if op == 2:
                    x, y = pick(0, n//size-1)*size+1, pick(0, n//size-1)*size+1
            if sample:
                x,y = [(5,7),(7,5),(5,5),(7,5),(3,5),(5,5),(1,4)][z]
            emit(op, x, y)
            if not big:
                if op == 1 and x != y:
                    rows[y].extend(rows[x])
                    rows[x] = []
                elif op == 2:
                    out.append(sum(i == j for i in rows[x] for j in rows[y]))
        elif t == 16:
            emit(l, r)
            if not big:
                out.append(min((s.bit_count() for s in range(1 << n) if s.bit_count()%2
                                and all(((s >> (x-1)) ^ (s >> (y-1))) & 1 == b
                                        for x, y, b in edges[l-1:r])), default=-1))
        else:
            u, v = interval()
            emit(l, r, u, v)
            if not big:
                pairs = product(range(l, r+1), range(u, v+1))
                if t == 15:
                    res = sum((i-j)**2 for i, j in pairs if (a[i]^a[j]).bit_count() in (2, 3))
                else:
                    res = sum(w[i]*w[j]*(dep[i]+dep[j]-2*dep[path(i, j)[-1]])**2
                              for i, j in pairs)
                out.append(res & mask)
    return "\n".join(lines)+"\n", out


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("ids", nargs="*", type=problem_id)
    parser.add_argument("--rounds", type=int, default=50)
    parser.add_argument("--stress", type=int, help="seed for a full-size run")
    parser.add_argument("--reuse", type=Path, help="directory with 03.exe etc.")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        for t in args.ids or limits:
            folder = Path(f"{t:02d}")
            exe = ((args.reuse or Path(tmp))/f"{t:02d}.exe").resolve()
            if not args.reuse:
                subprocess.run(["g++", "-std=c++17", "-O2", folder/"std.cpp", "-o", exe], check=True)
            big = args.stress is not None
            for seed in ([args.stress] if big else range(args.rounds+1)):
                data, ref = case(t, seed, big)
                start = time.perf_counter()
                got = subprocess.check_output([exe], input=data.encode(), timeout=120)
                elapsed = time.perf_counter()-start
                values = list(map(int, got.split()))
                if big:
                    expected = {3: 133333, 5: 40000, 9: 53333, 12: 37500}.get(t, limits[t])
                    assert len(values) == expected, (t, len(values), expected)
                    print(names[t], round(elapsed, 3), "seconds", sum(values) & mask, flush=True)
                elif ref != values:
                    raise ValueError((t, seed, data, ref, values))
            if not big:
                print(names[t], args.rounds+1, "OK", flush=True)
