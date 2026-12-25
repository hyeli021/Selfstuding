// 목표: 처음과 마지막 참 사이의 길이 구하기 (참 조건은 중앙 구간 400~623)
// 원리: 양 끝을 포함한다. 참이 없으면 0이다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 9
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return v >= 400 && v <= 623;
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
    int first = -1;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        if (x) {
            if (first < 0) first = i;
            result = i - first + 1;
        }
    }
    printf("%d\n", result);
    return 0;
}
