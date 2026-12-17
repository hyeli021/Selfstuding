// PDF 40~42쪽 | 이차 조사법 식을 C로 구현
#include <stdio.h>

#define TABLE_SIZE 10
#define EMPTY (-1)

int table[TABLE_SIZE];

int hash(int key) {
    return key % TABLE_SIZE;
}

// 예제에서는 0 이상의 키를 저장하고, 삽입 실패 시 -1을 반환한다.
int insert(int key) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        // 매번 처음 해시값에 i의 제곱을 더한다.
        int index = (hash(key) + i * i) % TABLE_SIZE;
        if (table[index] == EMPTY) {
            table[index] = key;
            return index;
        }
    }
    // 같은 칸을 다시 조사할 수 있어 다른 곳에 빈칸이 남아도 실패할 수 있다.
    return -1;
}

int main(void) {
    int keys[] = {22, 32, 42, 52};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = EMPTY;
    }
    for (int i = 0; i < n; i++) {
        int index = insert(keys[i]);
        if (index == -1) {
            printf("%d 삽입 실패\n", keys[i]);
        } else {
            printf("%d -> table[%d]\n", keys[i], index);
        }
    }
    return 0;
}
