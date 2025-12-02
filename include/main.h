#ifndef STRIO_MAIN_H
#define STRIO_MAIN_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t* data;   
    size_t length;
} strio;

strio str_new(const char* utf8);
void str_free(strio s);
size_t str_len(strio s);

strio str_concat(strio a, strio b);

#endif
