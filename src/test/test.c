#include "wree.h"

#include <stdio.h>

const char* test_str = "_&[a-z90-9A\\]B\\-C]*!";

char test_str_next_char(void)
{
    static int pos = 0;
    return test_str[pos++];
}

int main(void)
{
    wree_compile(test_str_next_char);
    return 0;
}
