"""Deterministic boundary-value matrix for ByteC arithmetic instructions.

The 500 cases are generated from fixed operand patterns. Each case runs in a
fresh ByteC process through tests/run_tests.py.
"""

def generated_critical_tests():
    cases = []

    def add_case(name, instruction, left, right, expected):
        source = (
            f"; @expect-output: {expected}\n"
            f"MOV a {left}\n"
            f"{instruction} a {right}\n"
            "PR a\n"
        )
        cases.append((name, source))

    # ADD: 100 signed values near large positive/negative ranges.
    for i in range(100):
        if i % 2 == 0:
            left = -(1 << 62) + (i + 1) * 100003
            right = (1 << 61) - (i + 3) * 97
        else:
            left = (1 << 62) - (i + 1) * 100003
            right = -(1 << 61) + (i + 3) * 97
        add_case(f"matrix_add_{i + 1:03}", "ADD", left, right, left + right)

    # SUB: values on both sides of zero, without signed overflow.
    for i in range(100):
        if i % 2 == 0:
            left = -(1 << 62) + (i + 1) * 100003
            right = -(1 << 61) + (i + 3) * 31
        else:
            left = (1 << 62) - (i + 1) * 100003
            right = (1 << 61) - (i + 3) * 31
        add_case(f"matrix_sub_{i + 1:03}", "SUB", left, right, left - right)

    # MUL: signed products, zero, unit factors, and increasingly large values.
    for i in range(100):
        if i == 0:
            left, right = 0, -(1 << 62)
        elif i == 1:
            left, right = -1, (1 << 62) - 1
        elif i == 2:
            left, right = 1, -(1 << 62)
        else:
            left = (i * 100003) * (-1 if i % 2 else 1)
            right = ((i + 7) * 7919) * (-1 if i % 3 else 1)
        add_case(f"matrix_mul_{i + 1:03}", "MUL", left, right, left * right)

    # DIV: non-zero signed divisors; expected result uses truncation toward zero.
    for i in range(100):
        left = ((1 << 62) - (i + 1) * 100003) * (-1 if i % 2 else 1)
        right = (i + 1) * (-1 if i % 3 == 0 else 1)
        quotient = abs(left) // abs(right)
        if (left < 0) != (right < 0):
            quotient = -quotient
        add_case(f"matrix_div_{i + 1:03}", "DIV", left, right, quotient)

    # MOD: signed dividends and divisors; remainder follows truncation toward zero.
    for i in range(100):
        left = ((1 << 62) - (i + 1) * 7919) * (-1 if i % 2 else 1)
        right = (i + 1) * (-1 if i % 3 == 0 else 1)
        quotient = abs(left) // abs(right)
        if (left < 0) != (right < 0):
            quotient = -quotient
        remainder = left - quotient * right
        add_case(f"matrix_mod_{i + 1:03}", "MOD", left, right, remainder)

    return cases
