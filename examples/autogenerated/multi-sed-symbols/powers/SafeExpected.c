#include "Probe.h"

int main(void)
{
    observe("unchanged_7", ( value(512.0f) ÷ value(512.0f) ), value(1.0f));
    observe("smallest", ( value(0x1p-80f) × value(0x1p-69f) ), value(0x1p-149f));
    observe("undo", ( value(0x1p100f) × ( value(0x1p28f) ÷ value(0x1p127f) ) ), value(2.0f));
    observe("negative_zero", reciprocal( value(1.0f) ), value(1.0f));
    return 0;
}
