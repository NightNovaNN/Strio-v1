#ifndef STRIO_ADV_H
#define STRIO_ADV_H

#include "main.h"

// simple find (returns index or -1)
int str_find(strio s, strio target);

// replace ALL occurrences
strio str_replace(strio s, strio old_sub, strio new_sub);

// uppercase / lowercase
strio str_upper(strio s);
strio str_lower(strio s);

#endif
