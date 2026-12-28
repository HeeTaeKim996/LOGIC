

// https://school.programmers.co.kr/learn/courses/30/lessons/42883

// 그리디로도 풀었던 문제다. 그리디로 푸는 것보다 단조스택으로 푸는 게 성능이 더 좋다


#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char* offset;
    int n;
} mstk;

void mstk_init(mstk* s, int cap)
{
    s->offset = (char*)malloc(cap * sizeof(char));
    s->n = 0;
}


char* solution(const char* number, int k)
{
    int n = strlen(number);

    mstk* s = (mstk*)malloc(sizeof(mstk));
    mstk_init(s, n + 1);

    for (int i = 0; i < n; ++i)
    {
        while (k > 0 && s->n > 0 && s->offset[s->n - 1] < number[i])
        {
            --s->n;
            --k;
        }

        s->offset[s->n++] = number[i];
    }

    s->n -= k;

    s->offset[s->n] = '\0';

    return s->offset;
}