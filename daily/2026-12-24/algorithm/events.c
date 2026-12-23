// 목표: 참으로만 이뤄진 부분 배열 수 구하기 (참 조건은 600 이상)
// 원리: 현재까지 연속된 참의 수만큼 새 구간이 생긴다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 12
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return v >= 600;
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
    int streak = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        streak = x ? streak + 1 : 0;
        result += streak;
    }
    printf("%d\n", result);
    return 0;
}
