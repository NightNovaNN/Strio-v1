#include "../include/extra.h"

int str_startswith(strio s, strio prefix) {
    if (prefix.length > s.length) return 0;
    for (size_t i = 0; i < prefix.length; i++)
        if (s.data[i] != prefix.data[i]) return 0;
    return 1;
}

int str_endswith(strio s, strio suffix) {
    if (suffix.length > s.length) return 0;
    size_t start = s.length - suffix.length;

    for (size_t i = 0; i < suffix.length; i++)
        if (s.data[start + i] != suffix.data[i]) return 0;

    return 1;
}
