/*
 * Minimal self-contained test binary.
 *
 * Deliberately does not depend on assert(): assert() is compiled out when
 * NDEBUG is defined, which silently turns a Release test run into a no-op.
 * A plain counter keeps the checks active in every build type.
 */

#include "greet.h"

#include <stdio.h>
#include <string.h>

static int failures = 0;

#define CHECK(cond)                                                                                \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                        \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

static void test_greet_returns_non_empty_string(void)
{
    const char *msg = greet();

    CHECK(msg != NULL);
    if (msg != NULL) {
        CHECK(strlen(msg) > 0);
    }
}

static void test_greet_name_builds_expected_string(void)
{
    char buf[32];

    CHECK(greet_name("world", buf, sizeof buf) == 0);
    CHECK(strcmp(buf, "Hello, world!") == 0);
}

static void test_greet_name_rejects_invalid_arguments(void)
{
    char buf[32];

    CHECK(greet_name(NULL, buf, sizeof buf) == -1);
    CHECK(greet_name("x", NULL, sizeof buf) == -1);
    CHECK(greet_name("x", buf, 0) == -1);
}

static void test_greet_name_detects_truncation(void)
{
    char buf[8];

    CHECK(greet_name("a-rather-long-name", buf, sizeof buf) == -1);
}

static void test_greet_name_fits_exactly_at_boundary(void)
{
    /* "Hello, ab!" is exactly 10 characters plus the NUL terminator. */
    char buf[11];

    CHECK(greet_name("ab", buf, sizeof buf) == 0);
    CHECK(strcmp(buf, "Hello, ab!") == 0);
}

int main(void)
{
    test_greet_returns_non_empty_string();
    test_greet_name_builds_expected_string();
    test_greet_name_rejects_invalid_arguments();
    test_greet_name_detects_truncation();
    test_greet_name_fits_exactly_at_boundary();

    if (failures != 0) {
        fprintf(stderr, "%d check(s) failed\n", failures);
        return 1;
    }

    puts("all checks passed");
    return 0;
}