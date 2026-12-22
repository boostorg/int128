# Copyright 2026 Matt Borland
# Distributed under the Boost Software License, Version 1.0.
# https://www.boost.org/LICENSE_1_0.txt

# Checks the simavr UART log of test_avr.cpp. Each "op lhs rhs result" line is recomputed with
# Python integers; the run fails on any mismatch, on a malformed line, or without the final
# "DONE <count>" line whose count matches the number of checked lines.

import re
import sys

MASK = (1 << 128) - 1
HEX128 = re.compile(r'[0-9a-f]{32}')

KNOWN_OPS = frozenset([
    'add', 'sub', 'mul', 'ult', 'slt', 'shl', 'shr', 'sar', 'udiv', 'umod', 'sdiv', 'smod',
    'ucmp', 'scmp', 'ucmp_u32', 'ucmp_u32_l', 'ucmp_i32', 'ucmp_i32_l',
    'scmp_u32', 'scmp_u32_l', 'scmp_i32', 'scmp_i32_l',
    'and', 'or', 'xor', 'not', 'sand', 'sor', 'sxor', 'snot', 'uneg', 'sneg', 'sabs',
    'uinc', 'udec', 'uinc_post', 'uinc_post_val', 'udec_post', 'udec_post_val',
    'sinc', 'sdec', 'sinc_post', 'sinc_post_val', 'sdec_post', 'sdec_post_val',
    'uadd_assign', 'usub_assign', 'umul_assign', 'uand_assign', 'uor_assign', 'uxor_assign',
    'ushl_assign', 'ushr_assign', 'udiv_assign', 'umod_assign',
    'sadd_assign', 'ssub_assign', 'smul_assign', 'sand_assign', 'sor_assign', 'sxor_assign',
    'sshl_assign', 'sshr_assign', 'sdiv_assign', 'smod_assign',
    'umul', 'smul', 'ushl', 'ushr', 'sshl',
])


def to_signed(x):
    return x - (1 << 128) if x >> 127 else x


def trunc_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def relations(x, y):
    # Bit 0 to 5: <, <=, >, >=, ==, !=
    return (int(x < y) | int(x <= y) << 1 | int(x > y) << 2 | int(x >= y) << 3 | int(x == y) << 4 | int(x != y) << 5)


def expected(op, a, b):
    sa, sb = to_signed(a), to_signed(b)
    # The lhs and rhs columns hold the operands widened to 128 bits (built-in integers sign extended
    # when signed), so a comparison of 128-bit patterns is a comparison of the original operands
    if op.startswith('ucmp'):
        return relations(a, b)
    if op.startswith('scmp'):
        return relations(sa, sb)
    if op in ('and', 'sand', 'uand_assign', 'sand_assign'):
        return a & b
    if op in ('or', 'sor', 'uor_assign', 'sor_assign'):
        return a | b
    if op in ('xor', 'sxor', 'uxor_assign', 'sxor_assign'):
        return a ^ b
    if op in ('not', 'snot'):
        return ~a
    if op in ('uneg', 'sneg'):
        return -a
    if op == 'sabs':
        return -sa if sa < 0 else a
    # The test increments then decrements, so the post forms start from a again
    if op in ('uinc', 'sinc', 'uinc_post_val', 'sinc_post_val'):
        return a + 1
    if op in ('udec', 'sdec', 'uinc_post', 'sinc_post', 'udec_post_val', 'sdec_post_val'):
        return a
    if op in ('udec_post', 'sdec_post'):
        return a + 1
    if op in ('uadd_assign', 'sadd_assign'):
        return a + b
    if op in ('usub_assign', 'ssub_assign'):
        return a - b
    if op in ('umul', 'smul', 'umul_assign', 'smul_assign'):
        return a * b
    if op in ('ushl', 'sshl', 'ushl_assign', 'sshl_assign'):
        return a << (b % 128)
    if op in ('ushr', 'ushr_assign'):
        return a >> (b % 128)
    if op in ('sshr_assign',):
        return sa >> (b % 128)
    if op == 'udiv_assign':
        return a // b
    if op == 'umod_assign':
        return a % b
    if op == 'sdiv_assign':
        return trunc_div(sa, sb)
    if op == 'smod_assign':
        return sa - sb * trunc_div(sa, sb)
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
            if len(fields) != 4 or not all(HEX128.fullmatch(x) for x in fields[1:]):
                continue
            if fields[0] not in KNOWN_OPS:
                failures += 1
                print('UNKNOWN operation ' + fields[0])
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
