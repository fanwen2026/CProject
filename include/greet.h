#ifndef C_TEMPLATE_GREET_H
#define C_TEMPLATE_GREET_H

#include <stddef.h>

/*
 * Returns a statically allocated greeting. Never returns NULL.
 * The caller must not free the returned pointer.
 */
const char *greet(void);

/*
 * Writes a personalized greeting into `buf`.
 *
 * Returns  0 on success.
 * Returns -1 if any argument is invalid (NULL pointer, zero buflen) or if
 *            the formatted greeting does not fit in `buf` (truncation).
 *            On failure the contents of `buf` are unspecified.
 */
int greet_name(const char *name, char *buf, size_t buflen);

#endif /* C_TEMPLATE_GREET_H */
