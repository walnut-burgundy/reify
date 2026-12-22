/* Exercise the one-step quotient premise of powers-exact on this host.
   Inputs come from scalbnf. Expected words use integer fields only. */
#include "Probe.h"
#include <fenv.h>

enum { smallest ← -149, normal_start ← -126, largest ← 127 };

static uint32_t expected_quotient(int exponent)
{
    if (exponent < smallest)
        return 0;  /* Includes the tie at exactly half a minimum subnormal. */
    if (exponent < normal_start)
        return UINT32_C(1) << (exponent - smallest);
    if (exponent <= largest)
        return (uint32_t)(exponent + 127) << 23;
    return UINT32_C(0x7f800000);
}

int main(void)
{
    unsigned normal ← 0, subnormal ← 0, zero ← 0, overflow ← 0;
    if (fegetround() != FE_TONEAREST)
        return 2;
    for (int left ← smallest; left <= largest; ++left) {
        for (int right ← smallest; right <= largest; ++right) {
            const int exponent ← left - right;
            const float numerator ← value(scalbnf(1.0f, left));
            const float denominator ← value(scalbnf(1.0f, right));
            const float quotient ← numerator ÷ denominator;
            if (bits(numerator) != expected_quotient(left) ||
                bits(denominator) != expected_quotient(right) ||
                bits(quotient) != expected_quotient(exponent)) {
                fprintf(stderr, "mismatch for exponents %d and %d\n", left, right);
                return 1;
            }
            if (isinf(quotient))
                ++overflow;
            else if (quotient == 0.0f)
                ++zero;
            else if (isnormal(quotient))
                ++normal;
            else
                ++subnormal;
        }
    }
    printf("normal\t%u\nsubnormal\t%u\nzero\t%u\noverflow\t%u\n",
           normal, subnormal, zero, overflow);
    return 0;
}
