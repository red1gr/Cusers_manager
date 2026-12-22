#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

bool readLine(const char *prompt, char *buffer, size_t size) {
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(buffer, (int)size, stdin) == NULL) {
            return false;
        }

        size_t length = strcspn(buffer, "\n");
        if (buffer[length] == '\n' || feof(stdin)) {
            buffer[length] = '\0';
            return true;
        }

        /* The line did not fit: discard the rest and ask again. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        printf("Input too long.\n");
    }
}

bool readInt(const char *prompt, int min, int max, int *out) {
    char line[32];

    while (readLine(prompt, line, sizeof line)) {
        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);

        if (end != line && *end == '\0' && errno == 0 && value >= min && value <= max) {
            *out = (int)value;
            return true;
        }
        printf("Invalid number. Enter a value from %d to %d.\n", min, max);
    }
    return false;
}
