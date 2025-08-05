#include <stdio.h>

void format_float(char *buffer, int buffer_size, const char *format, float f) {
    int whole = (int)f;
    int frac = (int)((f - whole) * 10);

    // Handle negative values correctly
    if (f < 0 && frac < 0) frac = -frac;

    snprintf(buffer, buffer_size, format, whole, frac);
}

int positive_mod(int i, int n) {
    return (i % n + n) % n;
}
