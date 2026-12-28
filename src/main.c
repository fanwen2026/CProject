#include "greet.h"

#include <stdio.h>

int main(void)
{
    char buf[64];

    puts(greet());

    if (greet_name("developer", buf, sizeof buf) == 0) {
        puts(buf);
    }

    /* Sanity check: on Linux x86-64 (LP64) both of these must be 8.
     * If you ever see 4 here you are looking at a Windows or 32-bit build. */
    printf("sizeof(long)   = %zu\n", sizeof(long));
    printf("sizeof(void *) = %zu\n", sizeof(void *));
    printf("This is a test ");

    return 0;
}
