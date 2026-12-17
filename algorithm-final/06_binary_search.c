// PDF 9~10쪽 | 이진 탐색 의사코드를 C로 구현
#include <stdio.h>

// data는 오름차순으로 정렬된 배열이다.
int binarySearch(int data[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (data[mid] == target) {
            return mid;
        }
        if (data[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main(void) {
    int data[] = {6, 8, 12, 17, 25, 31, 40};
    int n = sizeof(data) / sizeof(data[0]);
    int target;

    printf("찾을 숫자 입력 : ");
    if (scanf("%d", &target) != 1) {
        return 1;
    }
    printf("인덱스 = %d\n", binarySearch(data, n, target));
    return 0;
}
