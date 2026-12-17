// PDF 33~36쪽 | 체이닝 탐색 그림을 C로 구현해 비교 횟수 확인
#include <stdio.h>

#define TABLE_SIZE 10

typedef struct Node {
    int key;
    struct Node *next;
} Node;

Node *table[TABLE_SIZE] = {NULL};

int hash(int key) {
    return key % TABLE_SIZE;
}

Node *search(int key, int *count) {
    Node *current = table[hash(key)];
    *count = 0;

    while (current != NULL) {
        (*count)++;
        if (current->key == key) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void printSearch(int key) {
    int count;
    Node *result = search(key, &count);
    printf("%d 탐색 %s (비교 %d회)\n", key, result ? "성공" : "실패", count);
}

int main(void) {
    // 예시 노드를 배열에 보관하고 같은 해시값을 갖는 노드를 연결한다.
    Node nodes[9];
    for (int i = 0; i < 9; i++) {
        int key = 12 + 10 * i;
        int index = hash(key);
        nodes[i].key = key;
        nodes[i].next = table[index];
        table[index] = &nodes[i];

        if (i == 0) {
            printSearch(12);  // 12만 있을 때
        }
    }

    printSearch(12);  // 92 -> 82 -> ... -> 12
    printSearch(22);
    printSearch(102);
    return 0;
}
