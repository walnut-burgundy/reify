#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    return 0;
}
