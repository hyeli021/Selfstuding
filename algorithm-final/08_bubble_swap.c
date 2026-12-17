// PDF 15~16쪽 | 버블 정렬 ① 이웃한 두 값만 비교하고 교환
#include <stdio.h>

void compareAndSwap(int arr[], int j) {
    if (arr[j] > arr[j + 1]) {
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
    }
}

int main(void) {
    int arr[] = {5, 3, 8, 1, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    compareAndSwap(arr, 0);
    for (int i = 0; i < n; i++) {
        printf("%d%c", arr[i], i == n - 1 ? '\n' : ' ');
    }
    return 0;
}
