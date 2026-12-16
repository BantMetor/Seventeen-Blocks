"""Generate maximum-size tests with closed-form answers, using no reference executable."""
import random
import sys
from check import limits, mask, problem_id


def generate(t, seed, data, answers):
    rng = random.Random(seed)
    n = limits[t]

    def write(*args):
        print(*args, file=data)

    def answer(x):
        print(x, file=answers)

    def span():
        return rng.randint(1, n//2), rng.randint(n//2+1, n)

    def pair_sum(k):
        return k*k*(k*k-1)//12

    def moments(l, r, step=1):
        c = (r-l)//step+1
        s = c*(c-1)//2
        return c, l*c+step*s, c*l*l+2*l*step*s+step*step*c*(c-1)*(2*c-1)//6

    def cross(a, b):
        c, s, z = a
        C, S, Z = b
        return c*Z+C*z-2*s*S

    if t == 12:
        write(n, n, n)
        active = 1 << 17
        size = [0]+[1]*active
        for i in range(1, n+1):
            x = (i-1)%active+1
            write(x, 1)
            if i > active:
                size[x] += 1
        count = 0
        step = 1
        while step < active and count < n:
            for i in range(1, active-step+1, 2*step):
                write(1, i+step, i)
                size[i] += size[i+step]
                count += 1
                if step >= 256 and count < n:
                    write(2, i, i)
                    answer(size[i]**2)
                    count += 1
                if count == n:
                    break
            step *= 2
        for _ in range(n-count):
            write(2, 1, 1)
            answer(n*n)
        return
    if t == 16:
        write(n, n, n-1)
        for i in range(1, n):
            write(i, i+1, 1)
    else:
        write(n, n)
    if t == 3:
        write(*([100000]*n))
    elif t == 5:
        write(*(-(i-n//2)**2 for i in range(1, n+1)))
    elif t == 8:
        write(*([1]*n))
        write(*range(1, n))
    elif t == 9:
        write(*([n]*n))
        write(*([mask-2]*n))
    elif t == 15:
        write(*(7*(i%2) for i in range(1, n+1)))
    elif t == 17:
        write(*([mask-2]*n))
        for i in range(1, n):
            write(i, mask)
    tag = 0
    for j in range(n):
        l, r = span()
        k = r-l+1
        if t == 3:
            if j%2 == 0:
                write(1, 1, n, 1)
                tag = min(tag+1, 99999)
            else:
                write(2, l, r, 100000-tag)
                answer(pair_sum(k) & mask)
        elif t == 5:
            if j%2 == 0:
                x = rng.randint(-10000, 10000)
                write(1, 1, n, x)
                tag += x
            else:
                write(2, l, r)
                peak = max(l, min(r, (n+tag)//2))
                answer((peak-l)*(n+tag-peak-l))
        elif t == 8:
            ask = min(10**18, pair_sum(k)+k*(k-1)//2+j%2)
            write(l, r, ask)
            answer(int(ask <= pair_sum(k)+k*(k-1)//2))
        elif t == 9:
            if j%3 == 0:
                write(1, l, rng.randint(n//2+1, n))
            else:
                write(2, l, r, rng.randint(1, n//2))
                answer((k-1)*9 & mask)
        elif t == 16:
            r = min(r, n-1)
            write(l, r)
            vertices = r-l+2
            low = vertices//2
            answer(low if low%2 else low+1 if vertices < n or vertices%2 else -1)
        else:
            u, v = span()
            write(l, r, u, v)
            if t == 17:
                answer(9*cross(moments(l, r), moments(u, v)) & mask)
            else:
                s = 0
                for parity in (0, 1):
                    a = moments(l+(l%2 != parity), r, 2)
                    b = moments(u+(u%2 == parity), v, 2)
                    s += cross(a, b)
                answer(s & mask)


if __name__ == "__main__":
    t = problem_id(sys.argv[1])
    with open(f"{t:02d}.in", "w") as data, open(f"{t:02d}.out", "w") as answers:
        generate(t, int(sys.argv[2]) if len(sys.argv) > 2 else 17, data, answers)
