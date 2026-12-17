// PDF 28~33쪽 | 체이닝의 노드 생성 코드와 삽입 그림을 C로 구현
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10

struct Node {
    int key;
    struct Node *next;
};

struct Node *table[TABLE_SIZE] = {NULL};

int hash(int key) {
    return key % TABLE_SIZE;
}

int insert(int key) {
    int index = hash(key);
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        return 0;
    }
    newNode->key = key;

    // 기존 첫 노드를 새 노드 뒤에 연결한 다음 맨 앞을 바꾼다.
    newNode->next = table[index];
    table[index] = newNode;
    return 1;
}

void freeTable(void) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        while (table[i] != NULL) {
            struct Node *old = table[i];
            table[i] = old->next;
            free(old);
        }
    }
}

int main(void) {
    int keys[] = {12, 22, 35, 32};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        if (!insert(keys[i])) {
            freeTable();
            return 1;
        }
    }
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("[%d] ", i);
        struct Node *current = table[i];
        while (current != NULL) {
            printf("%d -> ", current->key);
            current = current->next;
        }
        printf("NULL\n");
    }

    freeTable();
    return 0;
}
