/*
 * 목표: 버튼 기록에서 가운데 버튼을 가장 오래 연속으로 누른 구간을 찾는다.
 * 입력: 측정 횟수 N(1~10000), 이어서 버튼 상태 N개(각각 0~7).
 * 왼쪽 4, 가운데 2, 오른쪽 1을 더해 기록한다. 다른 버튼을 함께 눌러도 된다.
 * 출력: 가장 긴 구간의 시작 순번(1부터)과 연속 측정 횟수.
 * 동점이면 먼저 나온 구간을 선택한다. 한 번도 안 눌렀으면 0 0을 출력한다.
 * 입력 예시
 * 8
 * 0 2 3 7 4 6 2 0
 * 출력 예시
 * 2 3
 * 두 번째부터 2, 3, 7 모두 가운데 비트가 켜져 있다.
 */
#include <stdio.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n < 1 || n > 10000) {
        fprintf(stderr, "측정 횟수는 1~10000 사이여야 합니다.\n");
        return 1;
    }

    // 현재 구간과 최고 기록만 기억한다. 시간 O(N), 추가 공간 O(1).
    int current = 0, best = 0, start = 0;
    for (int i = 1; i <= n; ++i) {
        int mask;
        if (scanf("%d", &mask) != 1 || mask < 0 || mask > 7) {
            fprintf(stderr, "%d번째 측정값을 확인하세요.\n", i);
            return 1;
        }
        if ((mask & 2) == 0) {
            current = 0;
            continue;
        }
        ++current;
        // 구간이 끝나기를 기다리지 않아도 마지막 기록까지 반영된다.
        if (current > best) {
            best = current;
            start = i - current + 1;
        }
    }
    printf("%d %d\n", start, best);
    return 0;
}
