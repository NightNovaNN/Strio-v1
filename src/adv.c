#include "../include/adv.h"
#include <stdlib.h>
#include <ctype.h>

// simple find
int str_find(strio s, strio target) {
    if (target.length == 0 || target.length > s.length)
        return -1;

    for (size_t i = 0; i <= s.length - target.length; i++) {
        int match = 1;
        for (size_t j = 0; j < target.length; j++) {
            if (s.data[i+j] != target.data[j]) { match = 0; break; }
        }
        if (match) return i;
    }
    return -1;
}

strio str_upper(strio s) {
    strio out;
    out.length = s.length;
    out.data = malloc(sizeof(uint32_t) * s.length);

    for (size_t i = 0; i < s.length; i++)
        out.data[i] = (s.data[i] < 128) ? toupper(s.data[i]) : s.data[i];

    return out;
}

strio str_lower(strio s) {
    strio out;
    out.length = s.length;
    out.data = malloc(sizeof(uint32_t) * s.length);

    for (size_t i = 0; i < s.length; i++)
        out.data[i] = (s.data[i] < 128) ? tolower(s.data[i]) : s.data[i];

    return out;
}

strio str_replace(strio s, strio old_sub, strio new_sub) {
    strio result;
    result.length = 0;
    result.data = NULL;

    size_t i = 0;

    while (i < s.length) {
        int pos = -1;

        // Check if old_sub matches at position i
        if (i + old_sub.length <= s.length) {
            pos = 1;
            for (size_t j = 0; j < old_sub.length; j++) {
                if (s.data[i + j] != old_sub.data[j]) {
                    pos = -1;
                    break;
                }
            }
        }

        if (pos == 1) {
            // Append new_sub
            result.data = realloc(result.data,
                sizeof(uint32_t) * (result.length + new_sub.length));

            for (size_t j = 0; j < new_sub.length; j++)
                result.data[result.length + j] = new_sub.data[j];

            result.length += new_sub.length;
            i += old_sub.length; // advance
        } else {
            // Copy one char
            result.data = realloc(result.data,
                sizeof(uint32_t) * (result.length + 1));

            result.data[result.length] = s.data[i];
            result.length++;

            i++;
        }
    }

    return result;
}
