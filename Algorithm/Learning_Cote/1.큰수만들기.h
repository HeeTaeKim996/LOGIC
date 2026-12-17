

// https://school.programmers.co.kr/learn/courses/30/lessons/42883?language=c
// 로직이 인상깊다. char* number 에서 k개를 제거했을 때 최대 수가 되도록 하는 문제




#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

char* solution(const char* number, int k)
{
    int numLen = strlen(number);
    int answerLen = numLen - k;
    char* answer = (char*)malloc((answerLen + 1) * sizeof(char));
    answer[answerLen] = '\0';


    int jStart = 0;
    for (int i = 0; i < answerLen; ++i)
    {
        char max = 0;
        int hit;

        for (int j = jStart; j <= i + k; ++j)
        {
            if (number[j] > max)
            {
                max = number[j];
                hit = j;
            }
        }

        answer[i] = max;
        jStart = hit + 1;
    }

    return answer;
}