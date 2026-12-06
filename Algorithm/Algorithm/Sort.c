#include "Sort.h"



void swap(T* a, T* b)
{
	T t = *a;
	*a = *b;
	*b = t;
}









int cmp(T* a, T* b)
{
	if (*a == *b) return 0;
	if (*a > *b) return 1;
	return -1;
}















void bubbleSort(T* arr, int n)
{
#if 0 // V1
	for (int max = n - 1; max >= 1; --max)
	{
		for (int i = 0; i < max; ++i)
		{
			if (cmp(&arr[i], &arr[i + 1]) > 0)
			{
				swap(&arr[i], &arr[i + 1]);
			}
		}
	}
#elif 0 // V2 : 회전 때 교환이 한번도 일어나지 않았다면, 이미 모두 정렬된 것이기에, 바로 종료
	for (int max = n - 1; max >= 1; --max)
	{
		bool exchanged = false;
		for (int i = 0; i < max; ++i)
		{
			if (cmp(&arr[i], &arr[i + 1]) > 1)
			{
				swap(&arr[i], &arr[i + 1]);
				exchanged = true;
			}
		}

		if (exchanged == false) return;
	}
#else
	// V3 : 왼쪽 -> 오른쪽으로의 버블 정렬 기준, 회전때마다 마지막으로 정렬된 위치를 기록.
	//		다음 회전시, 해당 위치까지만 회전 ( 마지막 정렬 기록이니, 그 이후는 이미 정렬이 완성 상태)
	//		회전 때 정렬이 아얘 없을시(k == 0), 종료
	int k = n - 1;
	while (k > 0)
	{
		int last = 0;
		for (int i = 0; i < k; ++i)
		{
			if (cmp(&arr[i], &arr[i + 1]) > 0)
			{
				swap(&arr[i], &arr[i + 1]);
				last = i;
			}
		}

		k = last;
	}

#endif

}




void selectionSort(T* arr, int n)
{
	for (int i = 0; i < n - 1; ++i)
	{
		int min = i;
		for (int j = i + 1; j < n; ++j)
		{
			if (cmp(&arr[j], &arr[min]) < 0)
			{
				min = j;
			}
		}

		swap(&arr[i], &arr[min]);
	}
}







void insertionSort(T* arr, int n)
{
	for (int i = 1; i < n; ++i)
	{
		T mover = arr[i];
		int j = i;
		for (; j > 0 && cmp(&mover, &arr[j - 1]) < 0; --j)
		{
			arr[j] = arr[j - 1];
		}

		arr[j] = mover;
	}
}

void shellSort(T* arr, int n)
{
#if 0	// V1
	for (int h = n / 2; h > 0; h /= 2)
	{
		for (int i = h; i < n; ++i)
		{
			T mover = arr[i];
			int j = i;
			for (; j >= h && cmp(&mover, &arr[j - h]) < 0; j -= h)
			{
				arr[j] = arr[j - h];
			}

			arr[j] = mover;
		}
	}
#else	// V2 : h 값이 서로의 배수가 되지 않도록, h = 3 * h + 1 로 할당
	int h = 1;
	for (; h < n; h = h * 3 + 1);

	for (; h > 0; h /= 3)
	{
		for (int i = h; i < n; ++i)
		{
			T mover = arr[i];
			int j = i;
			for (; j >= h && cmp(&mover, &arr[j - h]) < 0; j -= h)
			{
				arr[j] = arr[j - h];
			}

			arr[j] = mover;
		}
	}
#endif
}


















































































#if 0
// V1
// ■ 이해 정리
//	 ※ 아래 설명에서, x = arrs[mid]
// 
//	 □ 회전의 마지막 부분
//	 1) pl = mid - 1, pr = mid + 1
//		-> swap(mid-1, mid + 1) 
//		-> pl++ 로 pl = mid, pr-- 로 pr = mid
//		-> swap(mid, mid) (제라리 스왑)
//		-> pl = mid + 1, pr = mid - 1
//		-> pl <= pr 이 아니므로, 루프 종료. 이후 파티션은 partition(left, mid -1), partition(mid + 1, right)
//		   로 mid 를 제외하여 파티션이 진행
// 
//   2) pl = mid, pr = mid + 1
//		-> swap(mid, mid + 1)
//		-> pl++ 로 pl = mid + 1, pr-- 로 pr = mid
//		-> pl < pr 이 아니므로, 루프 종료. 이후 파티션은 partition(left, mid), partition(mid + 1, right)
//		   로 mid 를 한 partition 에 포함하여 파티션이 진행됨
//		
//	 3) pl = mid - 1, pr = mid 
//		-> 2) 와 같은 방식으로 하여, partition(left, mid - 1), partition(mid, right) 로 파티션 진행
//
//	 □ 파티션 중 mid 가 극단값일 때
//		- mid가 left에 위치하게 될 극단값이라 하자. 
//		  첫 회전에서 pl 은 무조건 compare(pl, x) >= 0 이므로, pl 은 left 에 고정됨
//		  첫 회전에서 pr 은 무조건 compare(pr, x) < 0 이므로, pr 은 mid 까지 내려옴
//		-> swap(left, mid) 로 하여, mid 가 left에 위치하게 됨
//		-> pl ++ 로 pl == left + 1, pr-- 로 pr = mid - 1
//		-> 두번째 회전에서 pl 은 무조건 compare(pl, x) > 0 이므로, pl 은 left + 1 에 고정됨
//		-> 두번째 회전에서 pr 은 무조건 compare(pr, x) < 0 이므로, pr 은 mid(현 left인) 까지 내려옴
//		-> pl(left + 1) > pr(left) 이므로, 루프가 종료
//		-> left == pr(left) 이므로, partition 하나는 진행 안되고,
//		   pl < right 인 partition(left + 1, right)만 진행됨
static void _qsort(T* arr, int left, int right)
{
	int pl = left;
	int pr = right;
	T x = arr[(left + right) / 2];

	while(1)
	{
		while (cmp(&arr[pl], &x) < 0) ++pl;
		while (cmp(&arr[pr], &x) > 0) --pr;

		if (pl > pr) break;

		swap(&arr[pl], &arr[pr]);
		++pl;
		--pr;
	};

	if (left < pr) _qsort(arr, left, pr);
	if (pl < right) _qsort(arr, pl, right);
}

void quickSort(T* arr, int n)
{
	_qsort(arr, 0, n - 1);
}
#elif 0 // V2 (성능 제일 좋음)
// ■ 이해 정리
	// □ threeSort 의 필요성
	// 앞선 V1 은 mid 가 left 또는 right 값이면, 한 파티션은 단일값, 나머지 한 파티션은 그 외 값들로 재귀호출 된다.
	// 그럼 최악으로 O(n) = n*2 가 될 수 있다.
	// 위 threeSort 를 사용시, left, mid, right 로 간단하게 셋을 스왑함으로 써, 재귀 파티션이 단일값으로 호출되는 것을
	// 방지한다.
	// 
	// + threeSort 사용시, left 는 x 기준 무조건 낮은 값, right 는 x 기준 무조건 높은 값이 된다.
	//   QuickSort 는 파티션이 X(기준) 를 기준으로 한쪽은 모두 이하 값, 한쪽은 모두 이상 값으로 나누는 것에 기반한다.
	//   따라서 left, right 는 성질이 확정되므로, 생략하여 pl = left + 1; pr = right - 1; 에서부터 정렬을 
	//   시작할 수 있다.
	// 
	// □ SWAP(mid, right -1) 의 필요성
	// 앞선 V1 의 설명에서 보다시피, 정렬시 mid 는 최소 한번 스왑된다.
	// ( left = mid - 1, right = mid + 1 인 상황에서는 swap(mid, mid) 로 스왑,
	//  그 외 상황에서는 mid - 1 또는 mid + 1 과 스왑 )
	// QuickSort 는 기준점 X를 기준으로 왼쪽은 이하값, 오른쪽은 이상값이 오면 된다.
	// 그렇기에 mid 는 왼쪽 파티션이던, 오른쪽 파티션이던 어느 파티션에 위치하든 상관이 없다.
	// 따라서 mid 를 right -1 과 스왑하고, right - 1(기존 mid) 는 정렬에서 제외한다
	//  
	// ※ 실제로 아래 코드에서 right -1 과 mid 를 스왑하지 않고, 
	//   left + 1 과 mid를 스왑후 pl = left + 2; pr = right - 1;
	//   에서 시작하는 코드로 수정해도 동일하게 작동한다
	// 
	// 
	// ==> 위 두 방법을 사용시, left, right, right-1 를 정렬 검수에서 제외할 수 있기에 효율이 향상된다


static void threeSort(T* a, T* b, T* c)
{
	if (cmp(a, b) > 0) swap(a, b);
	if (cmp(b, c) > 0) swap(b, c);
	if (cmp(a, b) > 0) swap(a, b);
}


static void _qsort(T* arr, int left, int right)
{
	int mid = (left + right) / 2;

	threeSort(&arr[left], &arr[mid], &arr[right]);
	if (right - left < 3) return;

	T x = arr[mid];
	swap(&arr[mid], &arr[right - 1]);

	int pl = left + 1;  
	int pr = right - 2;

	while (1)
	{
		while (cmp(&arr[pl], &x) < 0) pl++;
		while (cmp(&arr[pr], &x) > 0) pr--;

		if (pl > pr) break;

		swap(&arr[pl], &arr[pr]);
		++pl;
		--pr;
	}

	if(left < pr) _qsort(arr, left, pr);
	if(pl < right) _qsort(arr, pl, right);
}

void quickSort(T* arr, int n)
{
	_qsort(arr, 0, n - 1);
}

#elif 0 // V3 (성능 좋음)
/*
	mid 를 right - 1로 빼두고, mid 기준으로 정렬.

	while 정렬이 끝나면,
	pl 이하는 mid 와 작거나 같고, pl 이상은 mid 와 크거나 같다
	따라서 swap(pl, mid) 를 하면,
	left ~ pl - 1 은 모두 pl(전 right) 와 작거나 같다.
	pl + 1 ~ right 는 모두 pl(전 right) 와 크거나 같다.

	따라서 이 버전에서는 pl(mid) 을 확정적으로 제외하고 정렬이 가능한 장점이 있다
	
	※ 다만 while 끝난 후 스왑이 한번 더 확정되기에, V2 가 성능이 근소하게 좋다 함
*/

static void threeSort(T* a, T* b, T* c)
{
	if (cmp(a, b) > 0) swap(a, b);
	if (cmp(b, c) > 0) swap(b, c);
	if (cmp(a, b) > 0) swap(a, b);
}
static void _qsort(T* arr, int left, int right)
{
	if (left >= right) return;

	int mid = (left + right) / 2;

	threeSort(&arr[left], &arr[mid], &arr[right]);
	if (right - left < 3) return;

	T x = arr[mid];
	swap(&arr[mid], &arr[right - 1]);

	int pl = left + 1;
	int pr = right - 2;

	while (1)
	{
		while (cmp(&arr[pl], &x) < 0) ++pl;
		while (cmp(&arr[pr], &x) > 0) --pr;

		if (pl > pr) break;

		swap(&arr[pl], &arr[pr]);
		++pl;
		--pr;
	}

	swap(&arr[pl], &arr[right - 1]);

	_qsort(arr, left, pl - 1);
	_qsort(arr, pl + 1, right);
}
void quickSort(T* arr, int n)
{
	_qsort(arr, 0, n - 1);
}



#elif 1 // V4 
// V3 의 안좋은 버전이다. 시험에 이버전으로 나온 적이 있어서 적어놓음

/* ※ while 문 내 pl <= pr

	위 V1, V2, V3 의 경우 while 문 내에 pl <= pr 검사가 없어도 된다.

	v1 의 경우, V1 의 주석 극단값에서 설명했듯, mid 가 pl ~ pr 내에 위치하기에, 
	pl, pr 의 상하한 위치가 한정되므로 문제 없다

	v2, v3 의 경우, 삼중정렬로 left, mid, right 가 정렬된다. mid인 x를 기준으로 검사하기에, 
	left 는 mid보다 무조건 작거나 같고, right 는 mid보다 크거나 같다.
	따라서 pl, pr 이 ++ -- 로 처음 pl ~ pr 의 위치를 벗어나도, left, right 가 초과하여 이동하는 것을 방지한다

	반면 v4 의 경우 mid 가 right 로 빠지면서도, 삼중정렬을 하지 않기에 pr 이 left 를 초과하여 무한히 -- 될 수 있다.
	따라서 while 문 내에 pl <= pr 이 있어야 한다
*/



static void _qsort(T* arr, int left, int right)
{
	if (left >= right) return;

	int x = arr[right];
	
	int pl = left;
	int pr = right - 1;

	while (1)
	{
		while (pl <= pr && cmp(&arr[pl], &x) < 0) ++pl;
		while (pl <= pr && cmp(&arr[pr], &x) > 0) --pr;

		if (pl > pr) break;

		swap(&arr[pl], &arr[pr]);
		++pl;
		--pr;
	}

	swap(&arr[pl], &arr[right]);

	_qsort(arr, left, pl - 1);
	_qsort(arr, pl + 1, right);
}
void quickSort(T* arr, int n)
{
	_qsort(arr, 0, n - 1);
}



#endif
















































































#include <string.h>
static void _mergeSort(T* arr, int left, int right, T* buffer)
{
	if (left == right) return;

	int mid = (left + right) / 2;

	_mergeSort(arr, left, mid, buffer);
	_mergeSort(arr, mid + 1, right, buffer);

	// 이후로 mid 는 우측 파티션의 포인터 역할을 하며, 
	// 아래 bufferCount 설정에 의해, left 부터 mid 까지 모두 좌측 파티션이 된다. 
	// [위 merge(left, mid) 에 의해 left ~ mid(포함) 까지 정렬됐으므로, L 을 통째로 버퍼로 옮겨야 함]
	++mid;

	int bufferCount = mid - left;
	memcpy(buffer, &arr[left], bufferCount * sizeof(T));

	// 이후로 left는 left ~ right 까지의 배열의 포인터 역할을 한다


	int bufferPointer = 0;
	while (bufferPointer < bufferCount && mid <= right)
		// 우측 파티션 또는 좌측 파티션이 모두 소진될 때까지 비교하여 삽입한다
	{
		arr[left++] = cmp(&buffer[bufferPointer], &arr[mid]) <= 0 ?
			buffer[bufferPointer++] : arr[mid++];
	}
	if (bufferPointer < bufferCount)
		// 좌측 파티션이 남은 경우, 잔여 공간에 일괄 복사한다
	{
		memcpy(&arr[left], &buffer[bufferPointer],
			(bufferCount - bufferPointer) * sizeof(T));
	}

	// 우측 파티션이 남은 경우에는, 아무 것도 처리할 필요가 없다. 
	// 우측 파티션 자체가 arrs 의 mid + 1 <= .. <= right 이기 때문 
}


void mergeSort(T* arr, int n)
{
	T* buffer = (T*)malloc(sizeof(T) * (n+1) / 2);
	// ※ buffer 사용 용도 보면, left ~ mid(포함) 까지니, (n+1) / 2 필요

	_mergeSort(arr, 0, n - 1, buffer);
}

























static void heapDown(T* arr, int parent, int lastChild)
{
	T mover = arr[parent];
	int child;
	for (; parent * 2 + 1 <= lastChild; parent = child)
	{
		child = parent * 2 + 1; // left Child

		if (child + 1 <= lastChild
			&& cmp(&arr[child + 1], &arr[child]) > 0)
		{
			child++;
			// rightChild 가 존재하며, rightChild 가 leftChild보다 
			// 크다면, child 를 rightChild로 변경
		}

		if(cmp(&mover, &arr[child]) >= 0) break;

		arr[parent] = arr[child];
	}

	arr[parent] = mover;
}

void heapSort(T* arr, int n)
{
	for (int i = n / 2 - 1; i >= 0; i--)
		// 마지막 자식은 n-1. 마지막 자식의 부모는 (n-1 -1) / 2 = n/2 - 1
	{
		heapDown(arr, i, n - 1);
		// 마치 i 부터 priority_queue 에 삽입하는 것처럼 하여, arrs 를 힙 정렬
	}

	for (int i = n - 1; i > 0; --i)
	{
		swap(&arr[0], &arr[i]);
		heapDown(arr, 0, i - 1);
		// top 을 i 위치로 옮기고(priority_queue 에서 pop하고), 
		// 자식이 i-1 까지만 있는 다는 가정하에, priority_queue 정렬
	}
}

void countingSort(T* arr, int n, T max)
{
	T* imos = (T*)calloc((max + 1), sizeof(T));
	T* buffer = (T*)malloc(sizeof(T) * n);

	for (int i = 0; i < n; ++i) imos[arr[i]]++;

	for (int i = 1; i <= max; ++i) imos[i] += imos[i - 1];

	for (int i = n - 1; i >= 0; --i) buffer[--imos[arr[i]]] = arr[i];

	memcpy(arr, buffer, sizeof(T) * n);
}



void radixSort(T* arr, int n, T max)
{
#if 0
	T* buffer = (T*)malloc(sizeof(T) * n);

	T level = 1;
	for (; max / level > 0; level *= 10)
	{
		int imos[10] = { 0 };

		for (int i = 0; i < n; ++i)
		{
			T index = (arr[i] / level) % 10;
			imos[index]++;
		}

		for (int i = 1; i <= 9; ++i)
		{
			imos[i] += imos[i - 1];
		}

		for (int i = n - 1; i >= 0; --i)
		{
			T index = (arr[i] / level) % 10;
			buffer[--imos[index]] = arr[i];
		}

		memcpy(arr, buffer, sizeof(T) * n);
	}
#else
	// V2 : 
	// 1) (10 제곱수 나누기) 가 아닌 (N 배수 우측 시프트) 로 수정하여, 효율 개선
	// 2) 루프 때마다 buffer -> arrs 복사를 하지 않고, buffer -> arrs || arrs -> buffer 를 번갈아 해서, 효율 개선



#define SHIFTING_CHUNK 4
#define READING_CHUNK 0x0f

	T* buffer = (T*)malloc(sizeof(T) * n);
	bool toBuffer = true;

	for (int shift = 0; (max >> shift) > 0; shift += SHIFTING_CHUNK)
	{
		T imos[READING_CHUNK + 1] = { 0 };

		if (toBuffer)
		{
			for (int i = 0; i < n; ++i)
			{
				T index = arr[i] >> shift & READING_CHUNK;
				imos[index]++;
			}
		}
		else
		{
			for (int i = 0; i < n; ++i)
			{
				T index = buffer[i] >> shift & READING_CHUNK;
				imos[index]++;
			}
		}


		for (int i = 1; i <= READING_CHUNK; ++i)
		{
			imos[i] += imos[i - 1];
		}


		if (toBuffer)
		{
			for (int i = n - 1; i >= 0; --i)
			{
				T index = arr[i] >> shift & READING_CHUNK;
				buffer[--imos[index]] = arr[i];
			}
		}
		else
		{
			for (int i = n - 1; i >= 0; --i)
			{
				T index = buffer[i] >> shift & READING_CHUNK;
				arr[--imos[index]] = buffer[i];
			}
		}


		toBuffer = !toBuffer;
	}


	if (toBuffer == false)
	{
		memcpy(arr, buffer, sizeof(T) * n);
	}

#endif
}













































































#include <string.h>
static void _test_sort(void(*sort)(T*, int), int temp)
{
	T arr[] = {3, 5, 8, 4, 2, 9, 1, 7, 6};

	T aim[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };

	sort(arr, 9);
	
	for (int i = 0; i < 9; ++i)
	{
		if (arr[i] != aim[i])
		{
			printf("Failed : %d\n", temp);
			break;
		}
	}
}

static void _test_radix_sort(void(*sort)(T*, int, int), int temp)
{
	T arr[] = { 45, 3, 99, 12, 3, 100, 0, 56, 45, 7,
				88, 12, 1, 64, 99, 23, 3, 77, 100, 30 };

	T aim[] = { 0, 1, 3, 3, 3, 7, 12, 12, 23, 30,
				45, 45, 56, 64, 77, 88, 99, 99, 100, 100 };

	sort(arr, 20, 100);

	for (int i = 0; i < 9; ++i)
	{
		if (arr[i] != aim[i])
		{
			printf("Failed : %d\n", temp);
			break;
		}
	}
}

void test_sort()
{
	int temp = 0;
	
	_test_sort(bubbleSort, temp++);
	
	_test_sort(selectionSort, temp++);

	_test_sort(insertionSort, temp++);

	_test_sort(shellSort, temp++);
	
	_test_sort(quickSort, temp++);

	_test_sort(mergeSort, temp++);

	_test_sort(heapSort, temp++);

	_test_radix_sort(countingSort, temp++);

	_test_radix_sort(radixSort, temp++);

	printf("Sort Done\n");
}