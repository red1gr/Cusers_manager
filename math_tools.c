#include <limits.h>
#include <stdio.h>
#include "math_tools.h"
#include "utils.h"

void mathMenu(void) {
    int choice, a, b;

    printf("\n1. Add\n2. Multiply\n");
    if (!readInt("Choose: ", 1, 2, &choice) ||
        !readInt("Enter A: ", INT_MIN, INT_MAX, &a) ||
        !readInt("Enter B: ", INT_MIN, INT_MAX, &b)) {
        return;
    }

    /* Widen first so large inputs cannot overflow. */
    long long result = choice == 1 ? (long long)a + b : (long long)a * b;
    printf("Result: %lld\n", result);
}
