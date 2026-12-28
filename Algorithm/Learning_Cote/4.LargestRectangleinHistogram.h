

// https://leetcode.com/problems/largest-rectangle-in-histogram/

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>



typedef struct
{
    int height;
    int start;
} comp;


typedef struct
{
    comp* offset;
    int n;
} stk;

void stk_init(stk* s, int cap)
{
    s->offset = (comp*)malloc(cap * sizeof(comp));
    s->n = 0;
}



int largestRectangleArea(int* heights, int n)
{
    int max = 0;

    stk* s = (stk*)malloc(sizeof(stk));
    stk_init(s, n);

    for (int i = 0; i < n; ++i)
    {
        //printf("Phase : %d\n", i + 1);

        int height = heights[i];
        if (s->n == 0 || s->offset[s->n - 1].height < height) // 스택 확장
        {
            comp* c = &s->offset[s->n++];
            c->height = height;
            c->start = i;
        }
        else // 스택 축소 또는 유지
        {
            while (s->n > 0 && s->offset[s->n - 1].height >= height)
            {
                // 끝나는 애들을 계산 
                // (..height == height 인 경우는 사실 계산 안해도 되는데, 처리 귀찮다)

                comp* c = &s->offset[--s->n];
                int width = i - c->start;
                int val = c->height * width;

                //printf("%d * %d = %d\n", c->height, width, val);

                if (val > max) max = val;

            }

            s->offset[s->n++].height = height;
        }
    }

    //printf("End : \n");
    while (s->n > 0)
    {
        comp* c = &s->offset[--s->n];
        int width = n - c->start;
        int val = c->height * width;

        //printf("%d * %d = %d\n", c->height, width, val);

        if (val > max) max = val;
    }


    return max;
}