#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    observe("too_small", ( ( value(-80.0f) + value(-70.0f) ) - value(-20.0f) ), value(-130.0f));
    return 0;
}
