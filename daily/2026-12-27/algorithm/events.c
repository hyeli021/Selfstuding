// 목표: 조건을 만족하는 서로 다른 두 위치의 쌍 수 구하기 (참 조건은 하위 2비트가 모두 1)
// 원리: 새 참은 앞서 만난 모든 참과 한 쌍씩 맺는다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 6
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return (v & 3) == 3;
}

int main(void) {
    int n, a[100];
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) return 1;
    for (int i = 0; i < n; ++i) {
        int v;
        if (scanf("%d", &v) != 1 || v < 0 || v > 1023) return 1;
        a[i] = transform(v);
    }

    int result = 0;
    int seen = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        if (x) {
            result += seen;
            ++seen;
        }
    }
    printf("%d\n", result);
    return 0;
}
