// PDF 17쪽 | 버블 정렬 ② 한 바퀴 돌면 최댓값이 맨 뒤로 간다.
#include <stdio.h>

void bubblePass(int arr[], int n) {
    for (int j = 0; j < n - 1; j++) {
        if (arr[j] > arr[j + 1]) {
            int temp = arr[j];
            arr[j] = arr[j + 1];
            arr[j + 1] = temp;
        }
    }
}

int main(void) {
    int arr[] = {5, 3, 8, 1, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    bubblePass(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d%c", arr[i], i == n - 1 ? '\n' : ' ');
    }
    return 0;
}
