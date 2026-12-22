#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    observe("mixed", ( value(7.0f) ÷ value(2.0f) ), value(5.0f));
    return 0;
}
