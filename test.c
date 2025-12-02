#include <stdio.h>
#include <stdlib.h>
#include "include/strio.h"

void print_strio(const char* name, strio s) {
    printf("%s = ", name);
    for (size_t i = 0; i < s.length; i++) {
        uint32_t c = s.data[i];
        if (c < 128)
            printf("%c", (char)c);
        else
            printf("[U+%X]", c);
    }
    printf("\n");
}

int main() {
    printf("=== BASIC STRING LOAD ===\n");
    strio a = str_new("Hello Strio!");
    print_strio("a", a);
    printf("len(a) = %zu\n\n", str_len(a));

    printf("=== UNICODE TEST ===\n");
    strio uni = str_new("नमस्ते 🌟🔥");
    print_strio("uni", uni);
    printf("len(uni) = %zu\n\n", uni.length);

    printf("=== CONCAT TEST ===\n");
    strio b = str_new(" | Concat Works!");
    strio c = str_concat(a, b);
    print_strio("c", c);
    printf("\n");

    printf("=== UPPERCASE / LOWERCASE ===\n");
    strio up = str_upper(c);
    strio lo = str_lower(c);
    print_strio("upper(c)", up);
    print_strio("lower(c)", lo);
    printf("\n");

    printf("=== SLICE TESTS ===\n");
    strio s1 = str_slice(a, 0, 5, 1);
    print_strio("slice(a,0,5)", s1);

    strio s2 = str_slice(a, 6, a.length, 1);
    print_strio("slice(a,6,end)", s2);

    strio s3 = str_slice(a, -6, -1, 1);
    print_strio("slice(a,-6,-1)", s3);

    strio s4 = str_slice(a, 0, a.length, 2);
    print_strio("slice(a,0,end,2)", s4);

    strio s5 = str_slice(a, a.length-1, -1, -1);
    print_strio("slice reverse", s5);
    printf("\n");

    printf("=== FIND TEST ===\n");
    strio find_target = str_new("Strio");
    int pos = str_find(a, find_target);
    printf("find(a, 'Strio') = %d\n\n", pos);

    printf("=== STARTSWITH / ENDSWITH ===\n");
    printf("startswith(a, 'Hello') = %d\n", str_startswith(a, str_new("Hello")));
    printf("endswith(a, '!') = %d\n\n", str_endswith(a, str_new("!")));

    printf("=== REPLACE TEST ===\n");
    strio r1 = str_replace(a, str_new("Strio"), str_new("STRIOOO"));
    print_strio("replace Strio->STRIOOO", r1);

    strio r2 = str_replace(a, str_new("l"), str_new("LL"));
    print_strio("replace l->LL", r2);
    printf("\n");

    printf("=== STRESS TEST LONG STRING ===\n");
    strio longstr = str_new("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
    strio long_slice = str_slice(longstr, 10, 40, 1);
    print_strio("long_slice", long_slice);
    printf("\n");

    printf("=== EMOJI SLICE TEST ===\n");
    strio em = str_new("🔥💀⚡WOW⚡💀🔥");
    print_strio("em", em);

    strio em_mid = str_slice(em, 2, 5, 1);
    print_strio("emoji slice center", em_mid);

    strio em_rev = str_slice(em, em.length-1, -1, -1);
    print_strio("emoji reverse", em_rev);
    printf("\n");

    printf("=== ALL TESTS COMPLETED ===\n");

    // FREE EVERYTHING
    str_free(a); str_free(b); str_free(c);
    str_free(up); str_free(lo);
    str_free(s1); str_free(s2); str_free(s3);
    str_free(s4); str_free(s5);
    str_free(find_target);
    str_free(r1); str_free(r2);
    str_free(longstr); str_free(long_slice);
    str_free(uni);
    str_free(em); str_free(em_mid); str_free(em_rev);

    return 0;
}
