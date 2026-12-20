#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <climits>







typedef struct
{
    int y;
    int x;
} Pos;



typedef struct
{
    Pos pos;
    bool passable;
    int dist;
} Node;








typedef struct
{
    Pos* offset;
    int head;
    int tail;
    int cap;
} Que;

void que_init(Que* que, int cap)
{
    que->offset = (Pos*)malloc(cap * sizeof(Pos));
    que->cap = cap;
    que->head = 0;
    que->tail = 0;
}

void que_enque(Que* que, Pos pos)
{
    que->tail = (que->tail + 1) % que->cap;
    que->offset[que->tail] = pos;
}


Pos que_deque(Que* que)
{
    que->head = (que->head + 1) % que->cap;
    return que->offset[que->head];
}

bool que_empty(Que* que)
{
    return que->head == que->tail;
}









Node** nodes;

int ySize;
int xSize;



bool isGoable(Pos* next)
{
    if (next->y < 0 || next->y >= ySize
        || next->x < 0 || next->x >= xSize) return false;


    Node* nextNode = &nodes[next->y][next->x];


    if (nextNode->passable == false) return false;

    if (nextNode->dist != INT_MAX) return false;

    return true;
}

















#include<vector>
using namespace std;

int solution(vector<vector<int>> maps_cpp)
{
    // to C
    ySize = maps_cpp.size();
    xSize = maps_cpp[0].size();
    int** maps = (int**)malloc(ySize * sizeof(int*));
    for (int y = 0; y < ySize; ++y)
    {
        maps[y] = (int*)malloc(xSize * sizeof(int));
        for (int x = 0; x < xSize; ++x)
        {
            maps[y][x] = maps_cpp[y][x];
        }
    }


    // play
    nodes = (Node**)malloc(ySize * sizeof(Node*));
    for (int y = 0; y < ySize; ++y)
    {
        nodes[y] = (Node*)malloc(xSize * sizeof(Node));
    }

    for (int y = 0; y < ySize; ++y)
    {
        for (int x = 0; x < xSize; ++x)
        {
            if (maps[y][x] == 1)
            {
                nodes[y][x].passable = true;
            }
            else
            {
                nodes[y][x].passable = false;
            }

            nodes[y][x].dist = INT_MAX;
            nodes[y][x].pos = { y, x };
        }
    }



    Que* que = (Que*)malloc(sizeof(Que));
    que_init(que, ySize * xSize);

    Pos aim = { ySize - 1, xSize - 1 };

    nodes[0][0].dist = 1;
    que_enque(que, { 0, 0 });
    while (que_empty(que) == false)
    {
        Pos curr = que_deque(que);

        //printf("%d, %d\n", curr.y, curr.x);

        if (curr.y == aim.y && curr.x == aim.x)
        {
            return nodes[curr.y][curr.x].dist;
        }


        static int dirs[4][2] =
        { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

        Node* currNode = &nodes[curr.y][curr.x];

        for (int i = 0; i < 4; ++i)
        {
            Pos next = { curr.y + dirs[i][0], curr.x + dirs[i][1] };

            if (isGoable(&next))
            {
                Node* nextNode = &nodes[next.y][next.x];
                nextNode->dist = currNode->dist + 1;

                que_enque(que, next);
            }
        }

    }




    return -1;
}