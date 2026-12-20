#include <stdio.h>
#include <stdlib.h>
#include <chrono>

void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// Mergesort: join two sorted parts, arr[left..mid] and arr[mid+1..right]
void mergeParts(int arr[], int temp[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k] = arr[i];
            i++;
        } else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }
    while (i <= mid) {
        temp[k] = arr[i];
        i++;
        k++;
    }
    while (j <= right) {
        temp[k] = arr[j];
        j++;
        k++;
    }
    for (int x = left; x <= right; x++) {
        arr[x] = temp[x];
    }
}

void mergeSortPart(int arr[], int temp[], int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = (left + right) / 2;
    mergeSortPart(arr, temp, left, mid);
    mergeSortPart(arr, temp, mid + 1, right);
    mergeParts(arr, temp, left, mid, right);
}

void mergeSort(int arr[], int n) {
    int* temp = new int[n];
    mergeSortPart(arr, temp, 0, n - 1);
    delete[] temp;
}

// Quicksort: the pivot is the last element. The smaller ones go to its left
int partition(int arr[], int left, int right) {
    int pivot = arr[right];
    int i = left;
    for (int j = left; j < right; j++) {
        if (arr[j] < pivot) {
            swap(arr[i], arr[j]);
            i++;
        }
    }
    swap(arr[i], arr[right]);
    return i;
}

void quickSortPart(int arr[], int left, int right) {
    if (left >= right) {
        return;
    }
    int p = partition(arr, left, right);
    quickSortPart(arr, left, p - 1);
    quickSortPart(arr, p + 1, right);
}

void quickSort(int arr[], int n) {
    quickSortPart(arr, 0, n - 1);
}

// Heapsort: move arr[i] down until it is bigger than its children
void moveDown(int arr[], int n, int i) {
    while (true) {
        int biggest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && arr[left] > arr[biggest]) {
            biggest = left;
        }
        if (right < n && arr[right] > arr[biggest]) {
            biggest = right;
        }
        if (biggest == i) {
            return;
        }
        swap(arr[i], arr[biggest]);
        i = biggest;
    }
}

void heapSort(int arr[], int n) {
    // make the heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        moveDown(arr, n, i);
    }
    // the biggest goes to the end, and the heap gets one element smaller
    for (int end = n - 1; end > 0; end--) {
        swap(arr[0], arr[end]);
        moveDown(arr, end, 0);
    }
}

bool isSorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

// Sorts a copy of data with the given function. Returns the time in milliseconds
double measure(void (*sortFunction)(int[], int), int data[], int n) {
    int* copy = new int[n];
    for (int i = 0; i < n; i++) {
        copy[i] = data[i];
    }

    auto start = std::chrono::steady_clock::now();
    sortFunction(copy, n);
    auto end = std::chrono::steady_clock::now();

    if (!isSorted(copy, n)) {
        printf("ERROR: the array is not sorted\n");
    }
    delete[] copy;

    std::chrono::duration<double, std::milli> ms = end - start;
    return ms.count();
}

int main() {
    int sizes[] = {10000, 100000, 1000000};
    srand(1);

    printf("%9s %14s %14s %14s\n", "n", "mergesort", "quicksort", "heapsort");
    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        int* data = new int[n];
        for (int i = 0; i < n; i++) {
            data[i] = rand();
        }

        double mergeTime = measure(mergeSort, data, n);
        double quickTime = measure(quickSort, data, n);
        double heapTime = measure(heapSort, data, n);
        printf("%9d %11.2f ms %11.2f ms %11.2f ms\n", n, mergeTime, quickTime, heapTime);

        delete[] data;
    }
    return 0;
}
