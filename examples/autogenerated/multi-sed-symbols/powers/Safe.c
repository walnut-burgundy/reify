#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    observe("smallest", ( value(-80.0f) + value(-69.0f) ), value(-149.0f));
    observe("undo", ( value(100.0f) + ( value(28.0f) - value(127.0f) ) ), value(1.0f));
    observe("negative_zero", negate_value( value(0.0f) ), value(0.0f));
    return 0;
}
