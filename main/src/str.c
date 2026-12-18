#include "str.h"

SIZE str_len(CSTR s)
{
    SIZE n = 0;

    while (s[n] != '\0') n++;

    return n;
}

S4 str_cmp(CSTR a, CSTR b)
{
    while (*a != '\0' && *a == *b)
    {
        a++;
        b++;
    }

    return (S4)(U1)*a - (S4)(U1)*b;
}