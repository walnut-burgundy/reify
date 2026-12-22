#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(9.0f) - value(9.0f) ), value(0.0f));
    observe("too_large", ( ( value(100.0f) + value(28.0f) ) - value(127.0f) ), value(1.0f));
    return 0;
}
