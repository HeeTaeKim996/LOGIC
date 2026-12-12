#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <climits>

#include <string.h>

typedef struct
{
    int* nextCosts;
    int cost;
} Node;

void node_init(Node* node, int n)
{
    node->nextCosts = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; ++i)
    {
        node->nextCosts[i] = INT_MAX;
    }
    node->cost = INT_MAX;
}


Node* nodes;
typedef int road[3];

int N;

// 문제마다 코드 다름
void initializeNodes(road* roads, int roadCount)
{
    nodes = (Node*)malloc(sizeof(Node) * N);

    for (int i = 0; i < N; ++i)
    {
        node_init(&nodes[i], N);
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


void bellmanFord(int start)
{
    nodes[start].cost = 0;

    int n = N;
    while (n-- > 0)
    {
        for (int i = 0; i < N; ++i)
        {
            Node* node = &nodes[i];
            if (node->cost == INT_MAX) continue;

            for (int j = 0; j < N; ++j)
            {
                int nextCost = node->nextCosts[j];
                if (nextCost == INT_MAX) continue;

                Node* nextNode = &nodes[j];
                int newCost = node->cost + nextCost;
                if (newCost < nextNode->cost)
                {
                    nextNode->cost = newCost;
                }
            }
        }
    }


    // + 음의 순환이 있는지 확인
    for (int i = 0; i < N; ++i)
    {
        Node* node = &nodes[i];
        for (int j = 0; j < N; ++j)
        {
            int nextCost = node->nextCosts[j];
            if (nextCost == INT_MAX) continue;

            if (node->cost + nextCost < nodes[j].cost)
            {
                printf("음의 순환 확인\n");
                return;
            }
        }
    }
}



#include <iostream>
#include <vector>
using namespace std;

int solution(int n, vector<vector<int> > road_cpp, int K)
{
    // to C    
    int roadCount = road_cpp.size();
    road* roads = (road*)malloc(sizeof(road) * roadCount);

    for (int i = 0; i < roadCount; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            roads[i][j] = road_cpp[i][j] - 1;
        }
        roads[i][2] = road_cpp[i][2];
    }


    N = n;
    initializeNodes(roads, roadCount);


    // play
    bellmanFord(0);


    int answer = 0;
    for (int i = 0; i < N; ++i)
    {
        //printf("%d : %d\n", i + 1, nodes[i].cost);
        if (nodes[i].cost <= K)
        {
            answer++;
        }
    }






    return answer;
}