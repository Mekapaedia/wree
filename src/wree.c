#include "wree.h"
#include "wbba.h"

#include <stdio.h>

typedef enum _wree_comp_state
{
    WREE_COMP_NONE,
    WREE_COMP_CHAR,
    WREE_COMP_GROUP,
    WREE_COMP_ESCAPE,
    WREE_COMP_SUBMATCH
}
wree_comp_state;
void* wree_compile(char (*next_char)(void))
{
    wbba_pool_t pool[1024];
    char cur = 0;
    char next = 0;
    int state = WREE_COMP_NONE;
    void* group_first = NULL;
    void* group_cur = NULL;
    void* ret = NULL;
    void* ret_last = NULL;
    void* ret_next = NULL;

    if (next_char == NULL)
        return NULL;

    wbba_init(pool, sizeof(pool));

    next = next_char();
    if (next == '\0')
        return NULL;
    cur = next;
    next = next_char();

    while (cur != '\0')
    {
        if (state == WREE_COMP_NONE && cur != '[')
        {
            if (cur == '\\')
            {
                if (next == 'a')
                    cur = '\a';
                else if (next == 'b')
                    cur = '\b';
                else if (next == 'e')
                    cur = '\e';
                else if (next == 'f')
                    cur = '\f';
                else if (next == 'n')
                    cur = '\n';
                else if (next == 'r')
                    cur = '\r';
                else if (next == 't')
                    cur = '\t';
                else if (next == 'v')
                    cur = '\v';
                else if (next == '\\')
                    cur = '\\';
                else if (next == '[')
                    cur = '[';
                else if (next == '(')
                    cur = '(';
                else if (next == ']')
                    cur = ']';
                else if (next == ')')
                    cur = ')';
                else if (next == '.')
                    cur = '.';
                else if (next == '*')
                    cur = '*';
                else if (next == '+')
                    cur = '+';
                else if (next == '?')
                    cur = '?';
            }
            ret_next = wbba_malloc(pool, charsize(1));
            ((char*)ret_next)[0] = initheader(WREE_TYPE_CHAR, 0, 0, 0, 0);
            ((char*)ret_next)[1] = cur;
            ((wree_concat*)((char*)ret_next + 2))->next = NULL;
            if (ret_last != NULL)
            {
                ((char*)ret_last)[0] |= 1 << 2;
                ((wree_concat*)((char*)ret_last + 2))->next = ret_next;
            }
            ret_last = ret_next;
            if (ret == NULL)
                ret = ret_last;
        }
        else if (cur == '\\')
        {
            printf("\\%c\n", next);
            next = next_char();
        }
        else if (cur >= ' ' && cur <= '~')
        {
            if (next == '-')
            {
                next = next_char();
                if (next != '\\')
                {
                    printf("%c-%c\n", cur, next);
                }
                else
                {
                    next = next_char();
                    printf("%c-\\%c\n", cur, next);
                }
                next = next_char();
            }
            else
            {
                printf("%c\n", cur);
            }
        }
        else
        {
            printf("%c\n", cur);
        }
        cur = next;
        if (next != '\0')
            next = next_char();
    }

    ret_next = ret;
    while (1)
    {
        printf("ret: %c\n", ((char*)ret_next)[1]);
        if (!hasnext(((char*)ret_next)[0]))
            break;

        ret_next = ((wree_concat*)((char*)ret_next + 2))->next;
    }

    return ret;
}
