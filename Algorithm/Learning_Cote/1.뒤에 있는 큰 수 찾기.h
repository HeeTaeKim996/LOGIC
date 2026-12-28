


// https://school.programmers.co.kr/learn/courses/30/lessons/154539

// 단조스택이 아니고도 풀 수 있지만, 성능으로 볼 때 단조스택이 최선이다

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


typedef struct
{
    int* offset;
    int n;
} mstk;

void stk_init(mstk* s, int cap)
{
    s->offset = (int*)malloc(cap * sizeof(int));
    s->n = 0;
}

void stk_push(mstk* s, int val)
{
    while (s->n > 0 && s->offset[s->n - 1] <= val)
    {
        --s->n;
    }

    s->offset[s->n++] = val;
}


int* solution(int numbers[], size_t numbers_len)
{
    int* answer = (int*)malloc(numbers_len * sizeof(int));
    for (int i = 0; i < numbers_len; ++i)
    {
        answer[i] = -1;
    }

    mstk* s = (mstk*)malloc(sizeof(mstk));
    stk_init(s, numbers_len);

    for (int i = numbers_len - 1; i >= 0; --i)
    {
        for (int j = s->n - 1; j >= 0; --j)
        {
            if (s->offset[j] > numbers[i])
            {
                answer[i] = s->offset[j];
                break;
            }
        }

        stk_push(s, numbers[i]);
    }



    return answer;
}