#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    observe("quarter", value(0.25f), value(0.25f));
    return 0;
}
