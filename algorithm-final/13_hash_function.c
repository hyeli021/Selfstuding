// PDF 25~27쪽 | 나머지 연산을 이용한 해시 함수와 충돌
#include <stdio.h>

int hash(int key) {
    return key % 10;
}

int main(void) {
    int keys[] = {1107, 13, 23};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        printf("hash(%d) = %d\n", keys[i], hash(keys[i]));
    }
    return 0;
}
