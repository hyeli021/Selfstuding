// 목표: 10% 간격으로 반올림한 백분율 후 절댓값 합 구하기
// 원리: 변환 함수와 배열 순회를 분리한다. 배열 인덱스는 0부터 시작한다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 540
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return ((v * 10 + 511) / 1023) * 10;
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
        result += abs(x);
    }
    printf("%d\n", result);
    return 0;
}
