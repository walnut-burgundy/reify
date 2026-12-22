#include "Probe.h"

int main(void)
{
    observe("seven_minus_two", ( value(128.0f) ÷ value(4.0f) ), value(32.0f));
    observe("identity", value(1.0f), value(1.0f));
    observe("addition", ( value(8.0f) × value(16.0f) ), value(128.0f));
    observe("negative", reciprocal( value(8.0f) ), value(0x1p-3f));
    observe("negative_result", ( value(4.0f) ÷ value(128.0f) ), value(0x1p-5f));
    observe("right_difference", ( value(32.0f) ÷ ( value(4.0f) ÷ value(2.0f) ) ), value(16.0f));
    observe("left_difference", ( ( value(32.0f) ÷ value(4.0f) ) ÷ value(2.0f) ), value(4.0f));
    observe("nested_inverse", reciprocal( ( ( value(8.0f) × value(4.0f) ) ÷ ( value(1.0f) ÷ value(2.0f) ) ) ), value(0x1p-6f));
    observe("half_plus_half", ( power_of_two(0.5f) × power_of_two(0.5f) ), value(2.0f));
    observe("half_minus_half", ( power_of_two(0.5f) ÷ power_of_two(0.5f) ), value(1.0f));
    observe("three_halves", ( power_of_two(1.5f) ÷ power_of_two(0.5f) ), value(2.0f));
    observe("maximum_power", ( value(0x1p100f) × value(0x1p27f) ), value(0x1p127f));
    observe("overflow", ( value(0x1p100f) × value(0x1p28f) ), power_of_two(128.0f));
    observe("overflow_first", ( ( value(0x1p100f) × value(0x1p28f) ) ÷ value(0x1p127f) ), value(2.0f));
    observe("cancel_first", ( value(0x1p100f) × ( value(0x1p28f) ÷ value(0x1p127f) ) ), value(2.0f));
    observe("inverse_after_overflow", reciprocal( ( value(0x1p100f) × value(0x1p28f) ) ), value(0x1p-128f));
    observe("infinity_over_infinity", ( ( value(0x1p100f) × value(0x1p28f) ) ÷ ( value(0x1p90f) × value(0x1p38f) ) ), value(1.0f));
    observe("minimum_normal", ( value(0x1p-100f) ÷ value(0x1p26f) ), value(0x1p-126f));
    observe("minimum_subnormal", ( value(0x1p-80f) × value(0x1p-69f) ), value(0x1p-149f));
    observe("round_to_zero", ( value(0x1p-80f) × value(0x1p-70f) ), power_of_two(-150.0f));
    observe("underflow_first", ( ( value(0x1p-80f) × value(0x1p-70f) ) ÷ value(0x1p-20f) ), value(0x1p-130f));
    observe("rescale_first", ( value(0x1p-80f) × ( value(0x1p-70f) ÷ value(0x1p-20f) ) ), value(0x1p-130f));
    return 0;
}
