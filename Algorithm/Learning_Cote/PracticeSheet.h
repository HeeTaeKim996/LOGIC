#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


typedef int val;

typedef struct
{
    val* offset;
    int n;
    int cap;
} vec;

void vec_init(vec* v)
{
    v->cap = 1;
    v->n = 0;
    v->offset = (val*)malloc(v->cap * sizeof(val));
}

void vec_push_back(vec* v, val va)
{
    if (v->cap == v->n)
    {
        v->cap *= 2;
        v->offset = (val*)realloc(v->offset, v->cap * sizeof(val));
    }

    v->offset[v->n++] = va;
}

int cmp(const void* va, const void* vb)
{
    val a = *(val*)va;
    val b = *(val*)vb;

    if (a < b) return -1;
    return a > b;
}

void vec_makeSet(vec* v)
{
    if (v->n == 0) return;

    qsort(v->offset, v->n, sizeof(val), cmp);

    int n = 1;
    for(int i = 1; i < v->n; ++i)
    {
        if (v->offset[i - 1] == v->offset[i]) continue;

        v->offset[n++] = v->offset[i];
    }

    v->n = n;
}
























typedef struct Node
{
    int id;

    struct Node* parent;
    int rank;

    int nextCount;

    bool isTruable;
} Node;

Node** nodes;

void node_init(Node* node, int id)
{
    node->id = id;

    node->parent = NULL;
    node->rank = 0;

    node->nextCount = 0;
}

Node* getRoot(Node* node)
{
    if (node->parent == NULL) return node;

    node->parent = getRoot(node->parent);

    return node->parent;
}

void linkNodes(Node* a, Node* b)
{
    ++a->nextCount;
    ++b->nextCount;

    Node* rootA = getRoot(a);
    Node* rootB = getRoot(b);

    if (rootA == rootB) return;

    if (rootA->rank > rootB->rank)
    {
        rootB->parent = rootA;
    }
    else if (rootA->rank < rootB->rank)
    {
        rootA->parent = rootB;
    }
    else
    {
        rootB->parent = rootA;
        ++rootA->rank;
    }

}



























int trueCount;
int falseCount;

void checkGroup(vec* group)
{
    int tCount = 0;

    for (int i = 0; i < group->n; ++i)
    {
        Node* node = nodes[group->offset[i]];
        
        if((node->nextCount - 1 + node->id) % 2 == 0)
        {
            ++tCount;
        }
    }


    if (tCount == group->n - 1) ++trueCount;
    if (tCount == 1) ++falseCount;
}







#define NODES_MAX 1000000
int* solution(int node_ids[], size_t node_ids_len, int** edges, size_t edges_len, 
    size_t dummy) 
{
    nodes = (Node**)calloc(NODES_MAX + 1, sizeof(Node*));

    
    for (int i = 0; i < node_ids_len; ++i)
    {
        int id = node_ids[i];
        nodes[id] = (Node*)malloc(sizeof(Node));
        node_init(nodes[id], id);
    }

    for (int i = 0; i < edges_len; ++i)
    {
        Node* a = nodes[edges[i][0]];
        Node* b = nodes[edges[i][1]];

        linkNodes(a, b);
    }

    
    vec* rootNodes = (vec*)malloc(sizeof(vec));
    vec_init(rootNodes);

    for (int i = 0; i < node_ids_len; ++i)
    {
        Node* node = nodes[node_ids[i]];

        vec_push_back(rootNodes, getRoot(node)->id);
    }
    vec_makeSet(rootNodes);




    vec** groups = (vec**)calloc(NODES_MAX + 1, sizeof(vec*));
    for (int i = 0; i < rootNodes->n; ++i)
    {
        int rootId = rootNodes->offset[i];
        groups[rootId] = (vec*)malloc(sizeof(vec));
        vec_init(groups[rootId]);
    }

    for (int i = 0; i < node_ids_len; ++i)
    {
        Node* node = nodes[node_ids[i]];

        int rootId = getRoot(node)->id;
        
        vec_push_back(groups[rootId], node->id);
    }

    trueCount = 0;
    falseCount = 0;
    


    for (int i = 0; i < rootNodes->n; ++i)
    {
        checkGroup(groups[rootNodes->offset[i]]);
    }

    int* out = (int*)calloc(2, sizeof(int));
    out[0] = trueCount;
    out[1] = falseCount;
    return out;
}