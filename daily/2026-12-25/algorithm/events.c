// 목표: 가장 긴 교대 구간 길이 구하기 (참 조건은 홀수)
// 원리: 이웃한 상태가 같으면 현재 길이를 1로 되돌린다.
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: 12 0 600 711 1023 240 511 55 830 781 605 128 32
// 출력 예시: 3
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {
    return v % 2 == 1;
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
        streak = (i > 0 && x != a[i-1]) ? streak + 1 : 1;
        if (streak > result) result = streak;
    }
    printf("%d\n", result);
    return 0;
}
