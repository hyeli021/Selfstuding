// PDF 4쪽 | O(n) — 배열의 원소를 한 번씩 출력한다.
#include <stdio.h>

int main(void) {
    int numbers[] = {1, 2, 3, 4, 5};
    int n = sizeof(numbers) / sizeof(numbers[0]);

    for (int i = 0; i < n; i++) {
        printf("%d\n", numbers[i]);
    }
    return 0;
}
