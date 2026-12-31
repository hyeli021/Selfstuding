// 목표: 양옆이 거짓인 고립된 참 개수 구하기 (참 조건은 비트 5가 켜짐)
// 원리: 배열 양 끝은 이웃이 둘이 아니므로 제외한다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 0
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return (v & 32) != 0;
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
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        if (i > 0 && i+1 < n && x && !a[i-1] && !a[i+1]) ++result;
    }
    printf("%d\n", result);
    return 0;
}
