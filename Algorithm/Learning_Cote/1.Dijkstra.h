#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <climits>


typedef struct
{
    int cost;
    int prevIndex;
    int* nextCosts;
    bool visited;
} Node;

int n;
Node* nodes;

typedef int road[3];

// 문제마다 코드 다름
void initializeNodes(road* roads, int roadCount)
{
    nodes = (Node*)malloc(n * sizeof(Node));
    for (int i = 0; i < n; ++i)
    {
        Node* node = &nodes[i];

        node->cost = INT_MAX;
        node->visited = false;
        node->nextCosts = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; ++j)
        {
            node->nextCosts[j] = INT_MAX;
        }
    }


    for (int i = 0; i < roadCount; ++i)
    {
        int fromIndex = roads[i][0];
        int toIndex = roads[i][1];
        int cost = roads[i][2];
        Node* from = &nodes[fromIndex];
        Node* to = &nodes[toIndex];

        if (cost < from->nextCosts[toIndex])
        {
            from->nextCosts[toIndex] = cost;
        }
        if (cost < to->nextCosts[fromIndex])
        {
            to->nextCosts[fromIndex] = cost;
        }
    }
}


void dijkstra(int start)
{
    nodes[start].cost = 0;

    int n = n;
    while (n-- > 0)
    {
        int closestIndex = -1;
        int min = INT_MAX;

        for (int i = 0; i < n; ++i)
        {
            Node* node = &nodes[i];
            if (node->visited) continue;

            if (node->cost < min)
            {
                min = node->cost;
                closestIndex = i;
            }
        }


        if (closestIndex == -1) break;

        Node* closest = &nodes[closestIndex];
        closest->visited = true;

        int* nextCosts = closest->nextCosts;
        for (int i = 0; i < n; ++i)
        {
            if (closest->nextCosts[i] == INT_MAX) continue;

            int newCost = closest->cost + closest->nextCosts[i];
            if (newCost < nodes[i].cost)
            {
                nodes[i].cost = newCost;
                nodes[i].prevIndex = closestIndex;
            }
        }
    }
}









#include <iostream>
#include <vector>
using namespace std;






int solution(int n, vector<vector<int> > road_cpp, int K)
{
    // toC
    n = n;
    int roadCount = road_cpp.size();
    road* roads = (road*)malloc(roadCount * sizeof(road));

    for (int i = 0; i < roadCount; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            roads[i][j] = road_cpp[i][j] - 1;
        }
        roads[i][2] = road_cpp[i][2];
    }


    // play
    initializeNodes(roads, roadCount);

    dijkstra(0);

    int answer = 0;
    for (int i = 0; i < n; ++i)
    {
        //printf("%d : %d\n", i + 1, nodes[i].cost);

        if (nodes[i].cost <= K)
        {
            answer++;
        }
    }




    return answer;
}