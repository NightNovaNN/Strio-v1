#include "../include/slice.h"
#include <stdlib.h>

strio str_slice(strio s, int start, int end, int step) {
    if (step == 0) step = 1;

    // normalize negatives
    if (start < 0) start += s.length;
    if (end < 0) end += s.length;

    // clamp start
    if (start < 0) start = 0;
    if (start > (int)s.length) start = s.length;

    // clamp end for positive step
    if (step > 0) {
        if (end < 0) end = 0;
        if (end > (int)s.length) end = s.length;
    }

    // NEGATIVE STEP: PYTHON FIX
    if (step < 0) {
        end = end - 1;        // Python exclusive end
        if (end < -1) end = -1;
    }

    // count size
    int size = 0;
    if (step > 0) {
        for (int i = start; i < end; i += step) size++;
    } else {
        for (int i = start; i > end; i += step) size++;
    }

    // allocate
    strio out;
    out.length = size;
    out.data = malloc(sizeof(uint32_t) * size);

    // build
    int k = 0;
    if (step > 0) {
        for (int i = start; i < end; i += step)
            out.data[k++] = s.data[i];
    } else {
        for (int i = start; i > end; i += step)
            out.data[k++] = s.data[i];
    }

    return out;
}
