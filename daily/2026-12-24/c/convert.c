// 목표: 5V 기준으로 전압을 mV로 반올림 후 평균 초과 횟수 구하기
// 원리: 평균을 정수로 나누면 소수점이 사라진다. 값에 개수를 곱해 합계와 비교한다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 7
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return (v * 5000 + 511) / 1023;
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
    int total = 0;
    for (int k = 0; k < n; ++k) total += a[k];
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        if (x * n > total) ++result;
    }
    printf("%d\n", result);
    return 0;
}
