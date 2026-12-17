// PDF 7~9쪽 | 연결 리스트 순차 탐색
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

// 예제 실행을 위해 추가한 리스트 관리 함수
void freeList(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

void insertBack(Node **head, int data) {
    Node *newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        freeList(*head);
        fprintf(stderr, "메모리 할당 실패\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node *last = *head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = newNode;
}

Node *linearSearch(Node *head, int target) {
    Node *current = head;

    while (current != NULL) {
        if (current->data == target) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int main(void) {
    Node *head = NULL;
    insertBack(&head, 17);
    insertBack(&head, 8);
    insertBack(&head, 25);
    insertBack(&head, 31);
    insertBack(&head, 12);
    insertBack(&head, 40);
    insertBack(&head, 6);

    int target;
    printf("찾을 숫자 입력 : ");
    if (scanf("%d", &target) != 1) {
        freeList(head);
        return 1;
    }

    Node *result = linearSearch(head, target);
    if (result != NULL) {
        printf("%d를 찾았습니다.\n", target);
    } else {
        printf("%d를 찾지 못했습니다.\n", target);
    }

    freeList(head);
    return 0;
}
