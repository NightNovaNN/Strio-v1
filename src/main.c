#include "../include/main.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// UTF-8 → UTF-32 decoder
strio str_new(const char* utf8) {
    strio s;
    size_t len = strlen(utf8);

    s.data = malloc(sizeof(uint32_t) * len);
    s.length = 0;

    for (size_t i = 0; i < len;) {
        uint8_t c = utf8[i];

        if (c < 0x80) {
            s.data[s.length++] = c;
            i++;
        }
        else if ((c & 0xE0) == 0xC0) {
            s.data[s.length++] = ((c & 0x1F) << 6) | (utf8[i+1] & 0x3F);
            i += 2;
        }
        else if ((c & 0xF0) == 0xE0) {
            s.data[s.length++] = 
                ((c & 0x0F) << 12) |
                ((utf8[i+1] & 0x3F) << 6) |
                 (utf8[i+2] & 0x3F);
            i += 3;
        }
        else {
            s.data[s.length++] = 
                ((c & 0x07) << 18) |
                ((utf8[i+1] & 0x3F) << 12) |
                ((utf8[i+2] & 0x3F) << 6) |
                 (utf8[i+3] & 0x3F);
            i += 4;
        }
    }

    return s;
}

void str_free(strio s) {
    free(s.data);
}

size_t str_len(strio s) {
    return s.length;
}

strio str_concat(strio a, strio b) {
    strio s;
    s.length = a.length + b.length;
    s.data = malloc(sizeof(uint32_t) * s.length);

    for (size_t i = 0; i < a.length; i++)
        s.data[i] = a.data[i];

    for (size_t i = 0; i < b.length; i++)
        s.data[a.length + i] = b.data[i];

    return s;
}
