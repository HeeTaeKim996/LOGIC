#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



typedef struct Node
{
	int rank;
	struct Node* root;
} Node;

void node_init(Node* node)
{
	node->rank = 0;
	node->root = NULL;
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
	}
	else if (rootA->rank < rootB->rank)
	{
		rootA->root = rootB;
	}
	else
	{
		rootB->root = rootA;
		rootA->rank++;
	}
}



// ※ 단순히 연결시키고, 서로 같은 집단인지 확인하는 거라면, rank 없이 a에 b를 연결시키는
//   것도 가능하다. 다만 그러면 연결 할 때마다 루트가 자주 바뀌고, 그러면 getRoot 로
//   초기화 하는 작업도 반복되기에, 성능 면에서 좋지 않다 
//   (없어도 코테는 충분히 작동한다 함)