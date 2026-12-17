// PDF 5쪽 | O(n log n) — 바깥 반복마다 j가 1, 2, 4, ... 순서로 커진다.
#include <stdio.h>

int main(void) {
    int n = 8;

    for (int i = 0; i < n; i++) {
        for (int j = 1; j < n; j *= 2) {
            printf("*");
        }
    }
    printf("\n");
    return 0;
}
