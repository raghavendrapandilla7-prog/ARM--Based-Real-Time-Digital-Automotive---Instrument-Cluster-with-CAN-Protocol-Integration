#ifndef CHECK_H
#define CHECK_H

#include <stdio.h>
#include <string.h>

static int checks, failures;

#define CHECK(cond) do { \
    checks++; \
    if (!(cond)) { \
        failures++; \
        printf("%s:%d: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

#define REPORT() \
    (printf("%s: %d checks, %d failures\n", __FILE__, checks, failures), failures != 0)

#endif
