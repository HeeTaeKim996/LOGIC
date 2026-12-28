#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned char num;


typedef struct pos
{
    num y;
    num x;
} pos;

typedef struct
{
    pos* offset;
    int cap;
    int head;
    int tail;
} que;

que* q;

void que_init(que* q, int cap)
{
    q->offset = (pos*)malloc(cap * sizeof(pos));
    q->cap = cap;
    q->head = 0;
    q->tail = 0;
}

void que_enque(que* q, pos newPos)
{
    q->offset[q->tail] = newPos;
    q->tail = (q->tail + 1) % q->cap;
}

void que_deque(que* q)
{
    q->head = (q->head + 1) % q->cap;
}

pos que_front(que* q)
{
    return q->offset[q->head];

}

bool que_empty(que* q)
{
    return q->head == q->tail;
}



typedef struct
{
    int color;
    bool visited;
} dot;

dot** dots;

int M;
int N;

int maxSize;





void spoil(num sy, num sx)
{
    int scolor = dots[sy][sx].color;
    int size = 0;

    dots[sy][sx].visited = true;
    que_enque(q, { sy, sx });

    while (que_empty(q) == false)
    {
        pos p = que_front(q);
        que_deque(q);

        ++size;

        dot* d = &dots[p.y][p.x];

        static num dirs[4][2] = {
            {(num)-1, (num)0}, {(num)1, (num)0}, {(num)0, (num)-1}, 
            {(num)0, (num)1}
        };

        for (int i = 0; i < 4; ++i)
        {
            num newY = p.y + dirs[i][0];
            num newX = p.x + dirs[i][1];
            pos np = { newY,  newX};
            
            if (np.y < 0 || np.y >= M || np.x < 0 || np.x >= N) continue;
            
            dot* nd = &dots[np.y][np.x];
            if (nd->visited || nd->color != scolor) continue;

            nd->visited = true;
            que_enque(q, np);
        }
    }


    if (size > maxSize) maxSize = size;
}



#include <vector>
using namespace std;
vector<int> solution(int m, int n, vector<vector<int>> picture) 
{
    M = m;
    N = n;

    dots = (dot**)malloc(M * sizeof(dot*));
    for (int y = 0; y < M; ++y)
    {
        dots[y] = (dot*)malloc(N * sizeof(dot));

        for (int x = 0; x < N; ++x)
        {
            dot* d = &dots[y][x];
            d->color = picture[y][x];
            d->visited = false;
        }
    }

    q = (que*)malloc(sizeof(que));
    que_init(q, M * N);


    int count = 0;
    maxSize = 0;


    for (int y = 0; y < M; ++y)
    {
        for (int x = 0; x < N; ++x)
        {
            if (dots[y][x].visited == false && dots[y][x].color != 0)
            {
                ++count;
                spoil((num)y, (num)x);
            }
        }
    }



    vector<int> answer(2);
    answer[0] = count;
    answer[1] = maxSize;
    return answer;
}