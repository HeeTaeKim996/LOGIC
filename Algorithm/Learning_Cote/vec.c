#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef int T;

typedef struct vec
{
	T* offset;
	int n;
	int cap;
}vec;

void vec_init(vec* v, int cap)
{
	v->cap = cap;
	v->n = 0;
	v->offset = (T*)malloc(cap * sizeof(T));
}


void vec_push_back(vec* v, T t)
{
	if (v->n == v->cap)
	{
		v->cap *= 2;
		v->offset = (T*)realloc(v->offset, v->cap * sizeof(T));
	}

	v->offset[v->n++] = t;
}

T vec_pop_back(vec* v)
{
	return v->offset[--v->n];
}




int cmp(const void* va, const void* vb)
{
	T a = *(T*)va;
	T b = *(T*)vb;

	if (a < b) return -1;
	return a > b;
}

void vec_makeSet(vec* v)
{
	if (v->n == 0) return;

	qsort(v->offset, v->n, sizeof(T), cmp);

	int n = 1;
	for (int i = 1; i < v->n; ++i)
	{
		if (v->offset[i - 1] == v->offset[i]) continue;

		v->offset[n++] = v->offset[i];
	}
	v->n = n;
}