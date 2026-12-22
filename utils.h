#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stddef.h>

/* Both helpers return false only when input has ended (EOF). */
bool readLine(const char *prompt, char *buffer, size_t size);
bool readInt(const char *prompt, int min, int max, int *out);

#endif
