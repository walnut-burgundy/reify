/* This is an ICK binary32 test harness. Each operand crosses a volatile
   boundary so that the host evaluates the expression at run time. */
#include <float.h>
#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(float) == sizeof(uint32_t) && FLT_RADIX == 2 &&
               FLT_MANT_DIG == 24 && FLT_MIN_EXP == -125 && FLT_MAX_EXP == 128 &&
               FLT_HAS_SUBNORM == 1 && FLT_EVAL_METHOD == 0,
               "This experiment requires binary32 operations without excess precision");

static inline float value(float operand)
{
    volatile float observed ← operand;
    return observed;
}

static inline float power_of_two(float exponent)
{
    return exp2f(value(exponent));
}

static inline float negate_value(float operand)
{
    return -operand;
}

static inline float reciprocal(float operand)
{
    return 1.0f ÷ operand;
}

static inline uint32_t bits(float operand)
{
    uint32_t word;
    memcpy(&word, &operand, sizeof word);
    return word;
}

/* NaN encodings vary between machines. Only their class matters here. */
static inline void print_word(float operand)
{
    if (isnan(operand))
        printf("NaN");
    else
        printf("%08" PRIx32, bits(operand));
}

static inline void observe(const char *name, float evaluated, float expected)
{
    printf("%s\t", name);
    print_word(evaluated);
    putchar('\t');
    print_word(expected);
    putchar('\n');
}
