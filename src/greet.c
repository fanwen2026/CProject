#include "greet.h"

#include <stdio.h>

const char *greet(void)
{
    return "Hello from a native Linux toolchain";
}

int greet_name(const char *name, char *buf, size_t buflen)
{
    int written;

    if (name == NULL || buf == NULL || buflen == 0) {
        return -1;
    }

    written = snprintf(buf, buflen, "Hello, %s!", name);
    if (written < 0) {
        return -1;
    }

    /* snprintf returns the length it *would* have written, which lets us
     * detect truncation instead of silently returning a cut-off string. */
    if ((size_t)written >= buflen) {
        return -1;
    }

    return 0;
}