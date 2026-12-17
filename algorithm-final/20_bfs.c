// PDF 52~58쪽 | 너비 우선 탐색
#include <stdio.h>

#define V 5

// PDF 47~53쪽의 이웃 정점과 방문 순서에 맞춰 구성한 무방향 그래프
int graph[V][V] = {
    {0, 1, 1, 0, 1},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 1, 0},
    {0, 1, 1, 0, 0},
    {1, 0, 0, 0, 0}
};
int visited[V] = {0};

void bfs(int start) {
    int queue[V];
    int front = 0;
    int rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);

        for (int i = 0; i < V; i++) {
            if (graph[v][i] && !visited[i]) {
                // 같은 정점이 중복으로 들어가지 않도록 넣을 때 표시한다.
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

int main(void) {
    bfs(0);
    printf("\n");
    return 0;
}
