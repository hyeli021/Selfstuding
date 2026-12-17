// PDF 5쪽 | O(log n) — 반복할 때마다 size를 절반으로 줄인다.
#include <stdio.h>

int main(void) {
    int n = 16;
    int size = n;
    int count = 0;

    while (size > 1) {
        size /= 2;
        count++;
    }
    printf("반복 횟수 = %d\n", count);
    return 0;
}
