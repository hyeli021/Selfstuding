// PDF 47~53쪽 | 깊이 우선 탐색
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

void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);  // 방문 순서 확인용

    for (int i = 0; i < V; i++) {
        if (graph[v][i] && !visited[i]) {
            dfs(i);
        }
    }
}

int main(void) {
    dfs(0);
    printf("\n");
    return 0;
}
