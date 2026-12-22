#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    observe("wrong", ( value(7.0f) - value(2.0f) ), value(9.0f));
    return 0;
}
