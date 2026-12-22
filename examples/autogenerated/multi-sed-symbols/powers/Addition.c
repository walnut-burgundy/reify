#include "Probe.h"

int main(void)
{
    observe("seven_minus_two", ( value(7.0f) - value(2.0f) ), value(5.0f));
    observe("identity", value(0.0f), value(0.0f));
    observe("addition", ( value(3.0f) + value(4.0f) ), value(7.0f));
    observe("negative", negate_value( value(3.0f) ), value(-3.0f));
    observe("negative_result", ( value(2.0f) - value(7.0f) ), value(-5.0f));
    observe("right_difference", ( value(5.0f) - ( value(2.0f) - value(1.0f) ) ), value(4.0f));
    observe("left_difference", ( ( value(5.0f) - value(2.0f) ) - value(1.0f) ), value(2.0f));
    observe("nested_inverse", negate_value( ( ( value(3.0f) + value(2.0f) ) - ( value(0.0f) - value(1.0f) ) ) ), value(-6.0f));
    observe("half_plus_half", ( value(0.5f) + value(0.5f) ), value(1.0f));
    observe("half_minus_half", ( value(0.5f) - value(0.5f) ), value(0.0f));
    observe("three_halves", ( value(1.5f) - value(0.5f) ), value(1.0f));
    observe("maximum_power", ( value(100.0f) + value(27.0f) ), value(127.0f));
    observe("overflow", ( value(100.0f) + value(28.0f) ), value(128.0f));
    observe("overflow_first", ( ( value(100.0f) + value(28.0f) ) - value(127.0f) ), value(1.0f));
    observe("cancel_first", ( value(100.0f) + ( value(28.0f) - value(127.0f) ) ), value(1.0f));
    observe("inverse_after_overflow", negate_value( ( value(100.0f) + value(28.0f) ) ), value(-128.0f));
    observe("infinity_over_infinity", ( ( value(100.0f) + value(28.0f) ) - ( value(90.0f) + value(38.0f) ) ), value(0.0f));
    observe("minimum_normal", ( value(-100.0f) - value(26.0f) ), value(-126.0f));
    observe("minimum_subnormal", ( value(-80.0f) + value(-69.0f) ), value(-149.0f));
    observe("round_to_zero", ( value(-80.0f) + value(-70.0f) ), value(-150.0f));
    observe("underflow_first", ( ( value(-80.0f) + value(-70.0f) ) - value(-20.0f) ), value(-130.0f));
    observe("rescale_first", ( value(-80.0f) + ( value(-70.0f) - value(-20.0f) ) ), value(-130.0f));
    return 0;
}
