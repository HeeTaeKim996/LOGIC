/*
    RB 트리 직접 구현은 코드가 길다.
    아래처럼 하자
*/



#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>



typedef int T;

typedef struct
{
    T* offset;
    int cap;
    int n;

} oset;



void oset_init(oset* o, int cap)
{
    o->offset = (T*)malloc(cap * sizeof(T));
    o->cap = cap;
    o->n = 0;
}

void oset_push_back(oset* o, T val)
{
    if (o->n == o->cap)
    {
        o->cap *= 2;
        o->offset = (T*)realloc(o->offset, o->cap * sizeof(T));
    }

    o->offset[o->n++] = val;
}




int cmp(const void* va, const void* vb)
{
    T a = *(T*)va;
    T b = *(T*)vb;

    if (a == b) return 0;
    return a > b;
}


void oset_makeSet(oset* o)
{
    if (o->n == 0) return;

    qsort(o->offset, o->n, sizeof(T), cmp);

    int n = 1;
    for (int i = 1; i < o->n; ++i)
    {
        if (o->offset[i - 1] == o->offset[i]) continue;

        o->offset[n++] = o->offset[i];
    }

    o->n = n;
}