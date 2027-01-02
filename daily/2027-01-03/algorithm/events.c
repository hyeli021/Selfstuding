// 목표: 연속해서 세 번 참이 된 첫 끝 순번 구하기 (참 조건은 7로 나눈 나머지가 2 이하)
// 원리: 거짓에서 길이를 초기화하고 3이 되면 멈춘다. 없으면 0이다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 6
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return v % 7 <= 2;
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
        if (streak == 3) {
            result = i + 1;
            break;
        }
    }
    printf("%d\n", result);
    return 0;
}
