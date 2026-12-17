// PDF 42~44쪽 | 이중 해싱 식을 C로 구현
#include <stdio.h>

#define TABLE_SIZE 11
#define EMPTY (-1)

int table[TABLE_SIZE];

int h1(int key) {
    return key % 11;
}

int h2(int key) {
    return 1 + (key % 7);
}

// 예제에서는 0 이상의 키를 저장하고, 삽입 실패 시 -1을 반환한다.
int insert(int key) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        // h1은 시작 위치, h2는 한 번에 이동할 간격이다.
        int index = (h1(key) + i * h2(key)) % TABLE_SIZE;
        if (table[index] == EMPTY) {
            table[index] = key;
            return index;
        }
    }
    return -1;
}

int main(void) {
    int keys[] = {12, 23, 34};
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
