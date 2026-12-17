/*
    OSPF 다익스트라에서 Priority queue 를 사용해 비용을 구한다고 해서 구현해봤다
    C 에서 priority_queue 를 다 작성하다보니 코드가 길어졌다.

    LSDB(Link State DataBase) 가 구해졌다는 전제 하에, OSPF 는 
    아래의 다익스트라 알고리즘으로 홉 별 NextHop 을 구하지 않을까 싶다
*/




#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <climits>
#include <string.h>




typedef struct Node
{
    int cost;

    int ip;

    struct Node* prevForDebug;
    struct Node* nextHop;

    int index;

    struct Node** nextNodes;
    int* nextCosts;
    int n;
    int cap;
} Node;


void node_init(Node* node, int ip)
{
    node->cost = 0;
    node->prevForDebug = NULL;
    node->nextHop = NULL;
    node->index = -1;
    node->ip = ip;

    node->cap = 1;
    node->n = 0;

    node->nextNodes = (Node**)malloc(node->cap * sizeof(Node*));
    node->nextCosts = (int*)malloc(node->cap * sizeof(int));
}

void node_resize(Node* node, int cap)
{
    Node** nextNodes = (Node**)malloc(cap * sizeof(Node*));
    memcpy(nextNodes, node->nextNodes, node->cap * sizeof(Node*));

    free(node->nextNodes);
    node->nextNodes = nextNodes;


    int* nextCosts = (int*)malloc(cap * sizeof(int));
    memcpy(nextCosts, node->nextCosts, node->cap * sizeof(int));

    free(node->nextCosts);
    node->nextCosts = nextCosts;


    node->cap = cap;
}


void node_connect(Node* a, Node* b, int cost)
{
    if (a->n == a->cap) node_resize(a, a->cap * 2);
    if (b->n == b->cap) node_resize(b, b->cap * 2);

    a->nextNodes[a->n] = b;
    a->nextCosts[a->n++] = cost;

    b->nextNodes[b->n] = a;
    b->nextCosts[b->n++] = cost;
}

void node_free(Node* node)
{
    free(node->nextNodes);
    free(node->nextCosts);
}


int n;
typedef int road[3];
Node* nodes;


// 프로그래머스 배달 문제에는 road 지만, OSPF 에서는 LSDB 가 들어오겠지
void initialize(int n, road* roads, int roadCount)
{
    n = n;
    nodes = (Node*)malloc(n * sizeof(Node));

    for (int i = 0; i < n; ++i)
    {
        node_init(&nodes[i], i + 1);
    }

    int from = -1;
    int to = -1;

    for (int i = 0; i < roadCount; ++i)
    {
        road* road = &roads[i];
        if (from == roads[i][0] && to == roads[i][1]) continue;

        from = roads[i][0];
        to = roads[i][1];

        node_connect(&nodes[from], &nodes[to], roads[i][2]);
    }



    //for (int i = 0; i < n; ++i)
    //{
    //    Node* node = &nodes[i];

    //    printf("%d : \n", node->ip);
    //    for (int i = 0; i < node->n; ++i)
    //    {
    //        printf("%d : %d\n", node->nextNodes[i]->ip, node->nextCosts[i]);
    //    }
    //    printf("\n");
    //}
}














void heap_up(Node** offset, Node* mover)
{
    int child = mover->index;
    int parent;

    for (; child > 0; child = parent)
    {
        parent = (child - 1) / 2;

        Node* parentNode = offset[parent];
        if (parentNode->cost <= mover->cost) break;

        offset[child] = offset[parent];
        parentNode->index = child;
    }

    offset[child] = mover;
    mover->index = child;

    //printf("Child : %d\n", offset[child]->ip);
}

void heap_push(Node** offset, Node* node, int insertIndex)
{
    offset[insertIndex] = node;
    node->index = insertIndex;

    heap_up(offset, node);
}

void heap_pop(Node** offset, int lastChild)
{
    if (lastChild <= 0) return;

    Node* mover = offset[lastChild--];

    int child;
    int parent = 0;
    for (; parent * 2 + 1 <= lastChild; parent = child)
    {
        child = parent * 2 + 1;

        if (child < lastChild
            && offset[child + 1]->cost < offset[child]->cost)
        {
            ++child;
        }

        Node* childNode = offset[child];
        if (mover->cost <= childNode->cost) break;

        offset[parent] = childNode;
        childNode->index = parent;
    }

    offset[parent] = mover;
    mover->index = parent;

}











void dijkstra(int start)
{
    Node** offset = (Node**)malloc(n * sizeof(Node*));


    Node* startNode = &nodes[start];
    startNode->cost = 0;

    int heapSize = 0;
    heap_push(offset, startNode, heapSize++);


    while (heapSize > 0)
    {
        Node* node = offset[0];
        //printf("POP : %d \n", node->ip);

        heap_pop(offset, --heapSize);



        for (int i = 0; i < node->n; ++i)
        {
            Node* nextNode = node->nextNodes[i];
            int nextCost = node->nextCosts[i];

            if (nextNode->index == -1)
            {
                nextNode->cost = node->cost + nextCost;
                nextNode->prevForDebug = node;
                nextNode->nextHop = node == startNode ? nextNode : node->nextHop;

                heap_push(offset, nextNode, heapSize++);
            }
            else
            {
                int newCost = node->cost + nextCost;
                if (newCost < nextNode->cost)
                {
                    nextNode->cost = newCost;
                    nextNode->prevForDebug = node;
                    nextNode->nextHop = node == startNode ? nextNode : node->nextHop;

                    heap_up(offset, nextNode);
                }
            }
        }

    }


    free(offset);
}



























int cmp(const void* va, const void* vb)
{
    road* a = (road*)va;
    road* b = (road*)vb;

    if ((*a)[0] != (*b)[0])
    {
        if ((*a)[0] > (*b)[0]) return 1;
        return -1;
    }

    if ((*a)[1] != (*b)[1])
    {
        if ((*a)[1] > (*b)[1]) return 1;
        return -1;
    }

    return (*a)[2] > (*b)[2];
}




















#include <iostream>
#include <vector>
using namespace std;


int solution(int n, vector<vector<int> > road_cpp, int K)
{
    // toC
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
    qsort(roads, roadCount, sizeof(road), cmp);

    initialize(n, roads, roadCount);

    dijkstra(0);

    // 경로 확인
    //for (int i = 0; i < N; ++i)
    //{
    //    Node* node = &nodes[i];
    //    while (node)
    //    {
    //        printf("%d(%d) <- ", node->ip, node->cost);
    //        node = node->prevForDebug;
    //    }
    //    printf("\n");
    //}

    // startNode 기준 nextNode
    //for (int i = 1; i < N; ++i)
    //{
    //    Node* node = &nodes[i];

    //    printf("%d : %d\n", node->ip, node->nextHop->ip);
    //}



    int answer = 0;
    for (int i = 0; i < n; ++i)
    {
        if (nodes[i].cost <= K) ++answer;
        node_free(&nodes[i]);
    }
    free(roads);
    free(nodes); nodes = NULL;

    return answer;
}