#include <stdlib.h>

typedef struct {
    int val;
    int idx;
} Pair;

void merge(Pair* arr, int left, int mid, int right, int* counts, Pair* temp) {
    int i = left;      // pointer for left half
    int j = mid + 1;   // pointer for right half
    int k = left;      // pointer for temp array
    int rightCount = 0;

    while (i <= mid && j <= right) {
        if (arr[j].val < arr[i].val) {
            // Right element is strictly smaller than arr[i]
            rightCount++;
            temp[k++] = arr[j++];
        } else {
            // Add how many right-half elements jumped ahead of arr[i]
            counts[arr[i].idx] += rightCount;
            temp[k++] = arr[i++];
        }
    }

    // Leftover elements in the left half
    while (i <= mid) {
        counts[arr[i].idx] += rightCount;
        temp[k++] = arr[i++];
    }

    // Leftover elements in the right half
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    // Copy merged result back into arr
    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

void mergeSort(Pair* arr, int left, int right, int* counts, Pair* temp) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, counts, temp);
    mergeSort(arr, mid + 1, right, counts, temp);
    merge(arr, left, mid, right, counts, temp);
}

int* countSmaller(int* nums, int numsSize, int* returnSize) {
    *returnSize = numsSize;
    int* counts = (int*)calloc(numsSize, sizeof(int));
    Pair* arr = (Pair*)malloc(numsSize * sizeof(Pair));
    Pair* temp = (Pair*)malloc(numsSize * sizeof(Pair));

    for (int i = 0; i < numsSize; i++) {
        arr[i].val = nums[i];
        arr[i].idx = i;
    }

    mergeSort(arr, 0, numsSize - 1, counts, temp);

    free(arr);
    free(temp);
    return counts;
}