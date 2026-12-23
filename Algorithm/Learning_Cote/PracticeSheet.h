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

int cmp(const void* va, const void* vb)
{
    T a = *(T*)va;
    T b = *(T*)vb;

    if (a == b) return 0;
    return a > b;
}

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


























int solution(const char* in_message, int** spoilers, 
    size_t spoilSize, size_t spoiler_ranges_cols) 
{
    int n = strlen(in_message);
    char* message = (char*)malloc((n + 1) * sizeof(char));
    memcpy(message, in_message, (n + 1) * sizeof(char));

    oset* o = (oset*)malloc(sizeof(oset));
    oset_init(o, spoilSize);

    for (int i = 0; i < spoilSize; ++i)
    {
        int limit = spoilers[i][0];
        int curr = spoilers[i][1];

        if (curr == limit && message[curr] == ' ') continue;

        while (true)
        {
            int bef = curr - 1;
            if (bef < 0 || message[bef] == ' ')
            {
                oset_push_back(o, curr);

                if (curr - 1 <= limit) break;
            }

            --curr;
        }
    }

    oset_makeSet(o);

    /*for (int i = 0; i < o->n; ++i)
    {
        printf("%c(%d), ", message[o->offset[i]], o->offset[i]);
    }*/


    uset* u = (uset*)malloc(sizeof(uset));
    uset_init(u);


    int start = 0;
    int oIndex = 0;

#define IS_HIDED oIndex < o->n && start == o->offset[oIndex] 

    for (int i = 0; message[i]; ++i)
    {
        if (message[i] == ' ')
        {
            message[i] = '\0';

            if (IS_HIDED)
            {
                ++oIndex;

                //printf("숨겨진 : %s\n", &message[start]);
            }
            else
            {
                //printf("공개된 : %s\n", &message[start]);
                uset_insert(u, &message[start]);
            }

            start = i + 1;
        }
    }
    if (start < n)
    {
        if (IS_HIDED)
        {
            //printf("숨겨진 : %s\n", &message[start]);
        }
        else
        {
            //printf("공개된 : %s\n", &message[start]);
            uset_insert(u, &message[start]);
        }
    }
    
    int answer = 0;
    for (int i = 0; i < o->n; ++i)
    {
        char* c = &message[o->offset[i]];
        bool isNew = uset_insert(u, c);
        if (isNew) ++answer;
    }


    return answer;
}