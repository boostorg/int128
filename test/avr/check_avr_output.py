# Copyright 2026 Matt Borland
# Distributed under the Boost Software License, Version 1.0.
# https://www.boost.org/LICENSE_1_0.txt

# Checks the simavr UART log of test_avr.cpp. Each "op lhs rhs result" line is recomputed with
# Python integers; the run fails on any mismatch, on a malformed line, or without the final
# "DONE <count>" line whose count matches the number of checked lines.

import re
import sys

MASK = (1 << 128) - 1


def to_signed(x):
    return x - (1 << 128) if x >> 127 else x


def trunc_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def expected(op, a, b):
    sa, sb = to_signed(a), to_signed(b)
    if op == 'add':
        return a + b
    if op == 'sub':
        return a - b
    if op == 'mul':
        return a * b
    if op == 'ult':
        return int(a < b)
    if op == 'slt':
        return int(sa < sb)
    if op == 'shl':
        return a << (b % 128)
    if op == 'shr':
        return a >> (b % 128)
    if op == 'sar':
        return sa >> (b % 128)
    if op == 'udiv':
        return a // b
    if op == 'umod':
        return a % b
    if op == 'sdiv':
        return trunc_div(sa, sb)
    if op == 'smod':
        return sa - sb * trunc_div(sa, sb)
    raise ValueError('unknown operation ' + op)


def main():
    # simavr wraps each UART line in color codes and prints the newline as '.'
    ansi = re.compile(r'\x1b\[[0-9;]*m')
    checked = 0
    failures = 0
    done = None
    with open(sys.argv[1], errors='replace') as f:
        for raw in f:
            line = ansi.sub('', raw).strip().rstrip('.')
            fields = line.split()
            if len(fields) == 2 and fields[0] == 'DONE':
                done = int(fields[1])
                continue
            if len(fields) != 4 or fields[0] not in ('add', 'sub', 'mul', 'ult', 'slt', 'shl', 'shr', 'sar',
                                                     'udiv', 'umod', 'sdiv', 'smod'):
                continue
            op, a, b, result = fields[0], int(fields[1], 16), int(fields[2], 16), int(fields[3], 16)
            want = expected(op, a, b) & MASK
            checked += 1
            if result != want:
                failures += 1
                if failures <= 20:
                    print('MISMATCH {} {:032x} {:032x}: got {:032x} expected {:032x}'.format(op, a, b, result, want))

    print('checked {} results, {} mismatches'.format(checked, failures))
    if done is None:
        print('FAIL: the firmware did not finish (no DONE line)')
        return 1
    if done != checked:
        print('FAIL: the firmware reported {} results but {} were read'.format(done, checked))
        return 1
    if failures != 0 or checked == 0:
        print('FAIL')
        return 1
    print('PASS')
    return 0


if __name__ == '__main__':
    sys.exit(main())
