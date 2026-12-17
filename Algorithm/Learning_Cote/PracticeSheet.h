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


    int start = 0;
    for (int i = 0; i < answerLen; ++i)
    {
        char max = 0;
        int hit;

        for (int j = start; j <= i + k; ++j)
        {
            if (number[j] > max)
            {
                max = number[j];
                hit = j;
            }
        }

        answer[i] = max;
        start = hit + 1;
    }

    return answer;
}