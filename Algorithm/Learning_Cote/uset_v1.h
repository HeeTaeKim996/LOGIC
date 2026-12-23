
// (resize, 순회조회, delete) 를 배제하면 아래처럼 코드가 간단하다

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>



typedef char* key;
typedef unsigned long long Index;


#define ALLOC_SIZE (1ULL << (16)) // 2^n 을 전제
#define MASK ALLOC_SIZE - 1

typedef struct snode
{
    struct snode* next;
    key key;
} snode;

typedef struct
{
    snode** offset;
} uset;

void uset_init(uset* u)
{
    u->offset = (snode**)calloc(ALLOC_SIZE, sizeof(snode*));

    if (u->offset == NULL)
    {
        printf("!!크기초과!!\n");
    }
}

Index getIndex(key k)
{
    Index index = 0;

    for (int i = 0; k[i]; ++i)
    {
        index <<= 1;
        index += (Index)k[i];
    }

    return index & MASK;
}

bool isSame(key a, key b)
{
    return strcmp(a, b) == 0;
}

snode** uset_find(uset* u, key k)
{
    Index index = getIndex(k);

    snode** curr = &u->offset[index];

    while (*curr && isSame((*curr)->key, k) == false)
    {
        curr = &(*curr)->next;
    }

    return curr;
}

bool uset_insert(uset* u, key k)
{
    snode** curr = uset_find(u, k);
    if (*curr != NULL) return false;

    snode* newNode = (snode*)malloc(sizeof(snode));
    newNode->key = k;
    newNode->next = NULL;
    *curr = newNode;

    return true;
}