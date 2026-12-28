

// https://school.programmers.co.kr/learn/courses/30/lessons/468379

// 졸라게 어렵다. 단조 스택의 응용으로 단조 데크로 풀어야 한다

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>



size_t* board;
int max;
int M;
int N;

#define AT(y, x) board[(y) * N + x]


void speak(int my, int mx)
{
	for (int y = 0; y < M - my; ++y)
	{
		for (int x = 0; x < N - mx; ++x)
		{
			if (AT(y, x) == SIZE_MAX)
			{
				printf("M, ");
			}
			else
			{
				printf("%d, ", AT(y, x) + 1);
			}
		}
		printf("\n");
	}
	printf("\n");
}


typedef int T;

typedef struct
{
	T* offset;
	int head;
	int tail;
} mdeq;

void mdeq_init(mdeq* d, int cap)
{
	d->offset = (int*)malloc(cap * sizeof(int));
}

bool mdeq_empty(mdeq* d)
{
	return d->head == d->tail;
}

T mdeq_rear(mdeq* q)
{
	return q->offset[q->tail - 1];
}

T mdeq_front(mdeq* q)
{
	return q->offset[q->head];
}


int* solution(int m, int n, int h, int w, int** drops, size_t dropSize, size_t dummy)
{
	max = m * n;
	M = m;
	N = n;
	board = (size_t*)malloc(max * sizeof(size_t));

	for (int i = 0; i < max; ++i)
	{
		board[i] = SIZE_MAX;
	}


	for (int i = 0; i < dropSize; ++i)
	{
		AT(drops[i][0], drops[i][1]) = i;
	}

	//speak(0, 0);


	mdeq* d = (mdeq*)malloc(sizeof(mdeq));
	mdeq_init(d, m > n ? m : n);

	for (int y = 0; y < M; ++y)
	{
		d->offset[0] = 0;
		d->head = 0;
		d->tail = 1;


		for (int x = 1; x < w; ++x)
		{
			size_t val = AT(y, x);

			while (mdeq_empty(d) == false && val <= AT(y, mdeq_rear(d)))
			{
				--d->tail;
			}

			d->offset[d->tail++] = x;
		}

		AT(y, 0) = AT(y, mdeq_front(d));



		for (int x = 1; x <= n - w; ++x)
		{
			int newX = x + w - 1;
			size_t newVal = AT(y, newX);

			while (mdeq_empty(d) == false && newVal <= AT(y, mdeq_rear(d)))
			{
				--d->tail;
			}

			d->offset[d->tail++] = newX;

			while (mdeq_front(d) < x)
			{
				++d->head;
			}

			AT(y, x) = AT(y, mdeq_front(d));
		}
	}

	//speak(0, w - 1);


	for (int x = 0; x < N; ++x)
	{
		d->offset[0] = 0;
		d->head = 0;
		d->tail = 1;


		for (int y = 1; y < h; ++y)
		{
			size_t val = AT(y, x);

			while (mdeq_empty(d) == false && val <= AT(mdeq_rear(d), x))
			{
				--d->tail;
			}

			d->offset[d->tail++] = y;
		}

		AT(0, x) = AT(mdeq_front(d), x);



		for (int y = 1; y <= m - h; ++y)
		{
			int newY = y + h - 1;
			size_t newVal = AT(newY, x);

			while (mdeq_empty(d) == false && newVal <= AT(mdeq_rear(d), x))
			{
				--d->tail;
			}

			d->offset[d->tail++] = newY;

			while (mdeq_front(d) < y)
			{
				++d->head;
			}

			AT(y, x) = AT(mdeq_front(d), x);
		}
	}





	//speak(h - 1, w - 1);




	int* out = (int*)malloc(2 * sizeof(int));
	out[0] = 0;
	out[1] = 0;
	size_t max = 0;

	for (int y = 0; y <= m - h; ++y)
	{
		for (int x = 0; x <= n - w; ++x)
		{
			size_t val = AT(y, x);
			if (val > max)
			{
				max = val;
				out[0] = y;
				out[1] = x;
			}
		}
	}

	return out;
}