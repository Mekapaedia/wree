#ifndef __WREE_ENGINE_H__
#define __WREE_ENGINE_H__

typedef enum _wree_type
{
    WREE_TYPE_CHAR,
    WREE_TYPE_RANGE,
    WREE_TYPE_ANCHOR,
    WREE_TYPE_ALT
}
wree_type;

typedef enum _wree_next
{
    WREE_NEXT_CHAR,
    WREE_NEXT_CONCAT
}
wree_next;

typedef enum _wree_anchor
{
    WREE_ANCHOR_START,
    WREE_ANCHOR_END
}
wree_anchor;

typedef struct _wree_alt
{
    void* right;
    void* left;
}
wree_alt;

typedef struct _wree_concat
{
    void* next;
}
wree_concat;

#define getoffset(x, pos, size) (((x) >> pos) & size)
#define getbit(x, pos) (getoffset(x, pos, 1))
#define gettype(x) (getoffset(x, 0, 3))
#define ischar(x) (gettype(x) == WREE_TYPE_CHAR)
#define isrange(x) (gettype(x) == WREE_TYPE_RANGE)
#define isanchor(x) (gettype(x) == WREE_TYPE_ANCHOR)
#define isalt(x) (gettype(x) == WREE_TYPE_ALT)
#define hasnext(x) (getbit(x, 2))
#define getnext(x) (getbit(x, 3))
#define nextchar(x) (getnext(x) == WREE_NEXT_CHAR)
#define nextconcat(x) (getnext(x) == WREE_NEXT_CONCAT)
#define getinv(x) (getbit(x, 4))
#define getanchortype(x) (getbit(x, 4))
#define startanchor(x) (getanchortype(x) == WREE_ANCHOR_START)
#define endanchor(x) (getanchortype(x) == WREE_ANCHOR_END)
#define getaccept(x) (getbit(x, 5))
#define WREE_HEADER_SIZE sizeof(char)
#define nextsize(concat) (concat ? sizeof(wree_concat) : sizeof(char))
#define charsize(concat) (WREE_HEADER_SIZE + sizeof(char) + nextsize(concat))
#define rangesize(conat) (WREE_HEADER_SIZE + sizeof(char) + sizeof(char) + nextsize(concat))
#define anchorsize(concat) (WREE_HEADER_SIZE + nextsize(concat))
#define altsize(concat) (WREE_HEADER_SIZE + sizeof(wree_alt) + nextsize(concat))
#define initheader(type, hasnext, nexttype, inv_or_anchor_type, accept) ((type) | ((hasnext) << 2) | ((nexttype) << 3) | ((inv_or_anchor_type) << 4) | ((accept) << 5))

void* wree_compile(char (*next_char)(void));

#endif /* __WREE_ENGINE_H__ */
