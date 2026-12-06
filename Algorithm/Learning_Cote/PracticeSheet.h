#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



typedef struct Node
{
    int rank;
    struct Node* root;
} Node;

void node_init(Node* a)
{
    a->rank = 0;
    a->root = NULL;
}


Node* getRoot(Node* node)
{
    if (node->root == NULL) return node;

    node->root = getRoot(node->root);

    return node->root;
}

void unionNodes(Node* a, Node* b)
{
    Node* rootA = getRoot(a);
    Node* rootB = getRoot(b);

    if (rootA == rootB) return;

    if (rootA->rank > rootB->rank)
    {
        rootB->root = rootA;
        rootA->rank++;
    }
    else if (rootA->rank < rootB->rank)
    {
        rootA->root = rootB;
        rootB->rank++;
    }
    else
    {
        rootB->root = rootA;
        rootA->rank++;
    }
}


typedef int Cost[3];


int cmp(const void* va, const void* vb)
{
    Cost* a = (Cost*)va;
    Cost* b = (Cost*)vb;

    int ca = (*a)[2];
    int cb = (*b)[2];

    if (ca == cb) return 0;
    if (ca > cb) return 1;
    return -1;
}



#include <vector>
using namespace std;

int solution(int n, vector<vector<int>> costs_cpp) 
{
    int costsCount = costs_cpp.size();

    // to C
    Cost* costs = (Cost*)malloc(sizeof(Cost) * costsCount);
    for (int i = 0; i < costsCount; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            costs[i][j] = costs_cpp[i][j];
        }
    }

    qsort(costs, costsCount, sizeof(Cost), cmp);


    Node* nodes = (Node*)malloc(sizeof(Node) * n);
    for (int i = 0; i < n; ++i)
    {
        node_init(&nodes[i]);
    }


    int answer = 0;
    for (int i = 0; i < costsCount; ++i)
    {
        Node* rootA = getRoot(&nodes[costs[i][0]]);
        Node* rootB = getRoot(&nodes[costs[i][1]]);

        if (rootA != rootB)
        {
            unionNodes(rootA, rootB);
            answer += costs[i][2];
        }
    }



    return answer;
}