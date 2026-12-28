#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include <string.h>


typedef int key;
typedef int val;

typedef struct node
{
    int index;
    struct node* next;
    key k;
    val v;
} node;


typedef struct
{
    node** buckets;
    int cap;
    node dummy;
} umap;

void umap_init(umap* m, int cap)
{
    m->cap = cap;
    m->buckets = (node**)calloc(cap, sizeof(node*));
    m->dummy.next = NULL;
}

int umap_hash(umap* m, key k)
{
    while(k < 0) k += INT_MAX;
    return k % m->cap;
}

val* umap_at(umap* m, key k)
{
    int index = umap_hash(m, k);
    if(m->buckets[index] != NULL)
    {
        node* curr = m->buckets[index]->next;
        
        while(curr != NULL && curr->index == index)
        {
            if(curr->k == k)
            {
                return &curr->v;
            }
            
            curr = curr->next;
        }
    }
    
    node* created = (node*)calloc(1, sizeof(node)); // v 가 디펄트 0 이 되도록, calloc
    created->index = index;
    created->next = NULL;
    created->k = k;
    
    if(m->buckets[index] == NULL)
    {
        created->next = m->dummy.next;
        m->dummy.next = created;
        m->buckets[index] = &m->dummy;
        
        if(created->next != NULL)
        {
            m->buckets[created->next->index] = created;
        }
    }
    else
    {
        created->next = m->buckets[index]->next;
        m->buckets[index]->next = created;
    }
    
    
    return &created->v;
}

void umap_erase(umap* m, key k)
{
    int index = umap_hash(m, k);
    if(m->buckets[index] == NULL) return;
    
    node* prev = m->buckets[index];
    node* curr = prev->next;
    
    while(curr != NULL && curr->index == index)
    {
        if(curr->k == k)
        {
            prev->next = curr->next;
            
            if(curr->next != NULL)
            {
                int nextIndex = curr->next->index;
                
                if(nextIndex != index)
                {
                    m->buckets[nextIndex] = prev;
                }
            }
        
            if(prev == m->buckets[index]
                && (curr->next == NULL || curr->next->index != index))
            {
                m->buckets[index] = NULL;
            }
        
            free(curr);
            return;
        }
        
        prev = curr;
        curr = curr->next;
    }
}




void umap_test_printAll(umap* m)
{
    printf("test : ");
    node* curr = m->dummy.next;
    while (curr)
    {
        printf("(%d, %d),\t", curr->k, curr->v);
        curr = curr->next;
    }
    printf("\n");
}




























void test_unordered_map()
{
	umap* m = (umap*)malloc(sizeof(umap));
	umap_init(m, 5);

	*umap_at(m, 1) = 11;
    *umap_at(m, 2) = 22;
    *umap_at(m, 5) = 55;

	
	printf("%d, %d, %d\n", *umap_at(m, 1), *umap_at(m, 2),
		*umap_at(m, 5));

	umap_erase(m, 2);
	
    umap_test_printAll(m);
}