#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CHARS 256

typedef unsigned char byte;
typedef unsigned int uint32;


typedef struct Node
{
	byte ch;
	uint32 freq;
	struct Node* left;
	struct Node* right;
} Node;

typedef struct 
{
	Node* data[MAX_CHARS];
	int size;
} Heap;
// ※ freq 가 낮을 수록 heap 의 top




Node* newNode(byte ch, uint32 freq, Node* l, Node* r)
{
	Node* n = (Node*)malloc(sizeof(Node));
	n->ch = ch;
	n->freq = freq;
	n->left = l;
	n->right = r;

	return n;
}












/*--------------------
		Heap & Tree
---------------------*/
void heap_push(Heap* heap, Node* node)
{
	int i = heap->size++;
	while (i > 0)
	{
		int parent = (i - 1) / 2;
		if (heap->data[parent]->freq <= node->freq) break;

		heap->data[i] = heap->data[parent];
		i = parent;
	}

	heap->data[i] = node;
}

Node* heap_pop(Heap* heap)
{
	Node* top = heap->data[0];
	Node* last = heap->data[--heap->size];
	int i = 0;
	while (true)
	{
		int child = 2 * i + 1;
		if (child >= heap->size) break;

		if (child + 1 < heap->size
			&& heap->data[child]->freq > heap->data[child + 1]->freq)
		{
			child++; 
			// 오른쪽 자식이 존재하며, 왼쪽보다 작다(위에 있어야 한다)
		}

		if (last->freq <= heap->data[child]->freq) break;

		heap->data[i] = heap->data[child];
		i = child;
	}

	if (heap->size > 0)
	{
		heap->data[i] = last;
	}

	return top;
}



Node* buildTree(const uint32 freq[])
{
	Heap heap;
	heap.size = 0;

	for (int i = 0; i < MAX_CHARS; ++i)
	{
		if (freq[i] > 0)
		{
			heap_push(&heap, newNode((byte)i, freq[i], NULL, NULL));
		}
	}

	if (heap.size == 0) return NULL;

	while (heap.size > 1)
	{
		Node* a = heap_pop(&heap);
		Node* b = heap_pop(&heap);
		heap_push(&heap, newNode(0, a->freq + b->freq, a, b));
	}

	return heap_pop(&heap);
}












typedef unsigned long long word;
#define WORD_BIT_COUNT 64


typedef struct
{
	word code;
	byte len;
} Code;

void _buildCodes(Node* root, word code, int depth, Code table[])
{
	if (root == NULL) return;

	if (root->left == NULL && root->right == NULL)
	{
		table[root->ch].code = code;
		table[root->ch].len = depth ? depth
			: 1; // depth 가 0이면 루트 노드 하나에 ch 가 있으므로 1	

		return;
	}

	_buildCodes(root->left, code << 1, depth + 1, table);
	_buildCodes(root->right, code << 1 | 1, depth + 1, table);
}

void buildCodes(Node* root, Code table[])
{
	_buildCodes(root, 0, 0, table);
}















typedef struct
{
	word* buffer;
	size_t blocks;
	int bits;
} Encoded;




static void writeCode(Encoded* enc, word code, int len)
{
	int space = WORD_BIT_COUNT - enc->bits;

	if (len <= space)
	{
		enc->buffer[enc->blocks] |= code << (space - len);
		enc->bits += len;

		if (enc->bits == WORD_BIT_COUNT)
		{
			++enc->blocks;
			enc->bits = 0;
		}
	}
	else
	{
		int secondBits = len - space;

		word c = code >> secondBits;

		enc->buffer[enc->blocks++] |= c;
		
		c = code - (c << secondBits);
		enc->buffer[enc->blocks] |= 
			c << (WORD_BIT_COUNT - secondBits);
		enc->bits = secondBits;
	}
}


void encode(const char* text, Encoded* enc, Code codes[])
{
	enc->blocks = 0;
	enc->bits = 0;

	for (const char* p = text; *p; ++p)
	{
		Code* code = &codes[(byte)*p];
		writeCode(enc, code->code, code->len);
	}
}


void decode(Node* root, Encoded* enc, char* out)
{
	size_t totalBits = enc->blocks * WORD_BIT_COUNT + enc->bits;
	int outIndex = 0;

	if (root->left == NULL && root->right == NULL)
	{
		for (size_t i = 0; i < totalBits; ++i)
		{
			out[outIndex++] = root->ch;
		}

		out[outIndex] = '\0';
		return;
	}


	Node* curr = root;
	for (size_t i = 0; i < totalBits; ++i)
	{
		word block = enc->buffer[i / WORD_BIT_COUNT];
		int bit = (block >> 
			(WORD_BIT_COUNT - 1 - i % WORD_BIT_COUNT)) 
			& 1;

		curr = bit ? curr->right : curr->left;
		if (curr->left == NULL && curr->right == NULL)
		{
			out[outIndex++] = curr->ch;
			curr = root;
		}
	}

	out[outIndex] = '\0';
}






























void test_huffmanCoding()
{
	const char* text = "abracadabra alakazam";
	uint32 freq[MAX_CHARS] = { 0 };

	for (const char* p = text; *p; ++p)
	{
		freq[(byte)*p]++;
	}

	Node* root = buildTree(freq);

	Code codes[MAX_CHARS] = { 0 };
	buildCodes(root, codes);

	int textLen = strlen(text);

	Encoded enc;
	enc.buffer = (word*)calloc(textLen / 8 + 1, sizeof(word));
	encode(text, &enc, codes);
	
	char* out = (char*)malloc(sizeof(char) * textLen + 1);
	decode(root, &enc, out);


	printf("Encoded : %s\nTotalBits : %d", out,
		enc.blocks * WORD_BIT_COUNT + enc.bits);
}
