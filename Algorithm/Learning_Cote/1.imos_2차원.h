
// https://school.programmers.co.kr/learn/courses/30/lessons/92344



#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>



#include <vector>
using namespace std;

int solution(vector<vector<int>> board_cpp, vector<vector<int>> skill_cpp)
{
    // to C
    int ySize = board_cpp.size();
    int xSize = board_cpp[0].size();

    int** board = (int**)malloc((ySize + 1) * sizeof(int*));
    for (int i = 0; i <= ySize; ++i)
    {
        board[i] = (int*)calloc(xSize + 1, sizeof(int));
    }




    int skillSize = skill_cpp.size();
    int** skill = (int**)malloc(skillSize * sizeof(int*));
    for (int i = 0; i < skillSize; ++i)
    {
        skill[i] = (int*)malloc(5 * sizeof(int));
        memcpy(&skill[i][0], &skill_cpp[i][1], 4 * sizeof(int));
        skill[i][4] = skill_cpp[i][0] == 1 ? -skill_cpp[i][5] : skill_cpp[i][5];
    }

    //for (int i = 0; i < skillSize; ++i)
    //{
    //    for (int j = 0; j < 5; ++j)
    //    {
    //        printf("%d, ", skill[i][j]);
    //    }
    //    printf("\n");
    //}



    // dot point
    for (int i = 0; i < skillSize; ++i)
    {
        int* sk = skill[i];
        board[sk[0]][sk[1]] += sk[4];
        board[sk[0]][sk[3] + 1] -= sk[4];

        board[sk[2] + 1][sk[1]] -= sk[4];
        board[sk[2] + 1][sk[3] + 1] += sk[4];
    }

    // paint
    for (int y = 0; y <= ySize; ++y)
    {
        for (int x = 1; x <= xSize; ++x)
        {
            board[y][x] += board[y][x - 1];
        }
    }

    for (int x = 0; x <= xSize; ++x)
    {
        for (int y = 1; y <= ySize; ++y)
        {
            board[y][x] += board[y - 1][x];
        }
    }


    // 기존 것 반영
    for (int y = 0; y < ySize; ++y)
    {
        for (int x = 0; x < xSize; ++x)
        {
            board[y][x] += board_cpp[y][x];
        }
    }


    int answer = 0;
    for (int y = 0; y <= ySize; ++y)
    {
        for (int x = 0; x <= xSize; ++x)
        {
            if (board[y][x] > 0)
            {
                ++answer;
            }
            //printf("%2d ", board[y][x]);
        }
        //printf("\n");
    }





    return answer;
}