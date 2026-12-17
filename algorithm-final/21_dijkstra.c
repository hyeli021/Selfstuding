// PDF 59~61쪽 | 다익스트라의 인접 행렬과 거리 갱신 식으로 전체 과정 구현
#include <stdio.h>

#define V 5
#define INF 999999

// A, B, C, D, E 순서. INF는 직접 연결된 간선이 없다는 뜻이다.
int graph[V][V] = {
    {0,   2,   5,   INF, INF},
    {2,   0,   INF, 1,   4},
    {5,   INF, 0,   2,   INF},
    {INF, 1,   2,   0,   3},
    {INF, 4,   INF, 3,   0}
};

void dijkstra(int start, int dist[]) {
    int visited[V] = {0};

    for (int v = 0; v < V; v++) {
        dist[v] = INF;
    }
    dist[start] = 0;

    for (int step = 0; step < V; step++) {
        // 거리가 확정되지 않은 정점 중 출발점에서 가장 가까운 u를 고른다.
        int u = -1;
        int minDist = INF;
        for (int v = 0; v < V; v++) {
            if (!visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }
        if (u == -1) {
            break;  // 도달할 수 있는 정점을 모두 처리했다.
        }
        visited[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != INF) {
                // u를 거쳐 가는 경로가 더 짧으면 거리를 갱신한다.
                if (dist[v] > dist[u] + graph[u][v]) {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }
    }
}

int main(void) {
    int dist[V];
    dijkstra(0, dist);

    for (int v = 0; v < V; v++) {
        if (dist[v] == INF) {
            printf("A -> %c = INF\n", 'A' + v);
        } else {
            printf("A -> %c = %d\n", 'A' + v, dist[v]);
        }
    }
    return 0;
}
