// 목표: 참과 거짓의 개수가 같아지는 가장 긴 접두 구간 길이 구하기 (참 조건은 포화값 0 또는 1023)
// 원리: 첫 값부터 참은 +1, 거짓은 -1로 더해 0인 위치를 기록한다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 4
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return v == 0 || v == 1023;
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
    int balance = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        balance += x ? 1 : -1;
        if (balance == 0) result = i + 1;
    }
    printf("%d\n", result);
    return 0;
}
