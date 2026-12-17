// PDF 4쪽 | O(n²) — i 하나마다 j가 0부터 n - 1까지 돈다.
#include <stdio.h>

int main(void) {
    int n = 5;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d %d\n", i, j);
        }
    }
    return 0;
}
