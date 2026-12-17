// PDF 36~39쪽 | 선형 조사법의 삽입 절차와 순환 식을 C로 구현
#include <stdio.h>

#define TABLE_SIZE 10
#define EMPTY (-1)

int table[TABLE_SIZE];

int hash(int key) {
    return key % TABLE_SIZE;
}

// 예제에서는 0 이상의 키를 저장하고, 삽입 실패 시 -1을 반환한다.
int insert(int key) {
    int index = hash(key);

    // 테이블이 가득 차도 한 바퀴만 확인한다.
    for (int count = 0; count < TABLE_SIZE; count++) {
        if (table[index] == EMPTY) {
            table[index] = key;
            return index;
        }
        index = (index + 1) % TABLE_SIZE;
    }
    return -1;
}

int main(void) {
    int keys[] = {12, 22, 32, 42, 52, 8, 18, 38};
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
