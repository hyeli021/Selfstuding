// 목표: 연속한 참을 겹치지 않게 두 개씩 묶은 쌍 수 구하기 (참 조건은 200 미만 또는 800 초과)
// 원리: 두 개를 묶거나 거짓이 나오면 대기 상태를 지운다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 2
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return v < 200 || v > 800;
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
    int pending = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        if (x && pending) ++result;
        pending = x && !pending;
    }
    printf("%d\n", result);
    return 0;
}
