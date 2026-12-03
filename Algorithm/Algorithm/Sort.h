#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef int T;

void swap(T* a, T* b);

int cmp(T a, T b);


void bubbleSort(T* arr, int n);

void selectionSort(T* arr, int n);

void insertionSort(T* arr, int n);

void shellSort(T* arr, int n);

void quickSort(T* arr, int n);

void mergeSort(T* arr, int n);

void heapSort(T* arr, int n);

void countingSort(T* arr, int n, int max);

void test_sort();