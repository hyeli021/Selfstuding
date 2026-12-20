/*
 * 학습 목표
 *   구조체에 센서값의 합, 최솟값, 최댓값을 저장하고 포인터로 갱신한다.
 *   순간적으로 튄 값의 영향을 줄이기 위해 양 끝 값을 하나씩 빼고 평균을 구한다.
 *
 * 입력은 측정 횟수 N(3~10000)과 10비트 센서값 N개(각각 0~1023)이다.
 * 가장 작은 값이나 큰 값이 여러 번 나와도 각각 한 번만 뺀다.
 * 출력은 남은 N-2개 값의 평균을 소수 둘째 자리까지 표시한다.
 * 입력이 부족하거나 범위를 벗어나면 오류를 출력하고 종료한다.
 *
 * 입력 예시
 * 5
 * 0 498 501 503 1023
 * 출력 예시
 * 500.67
 * 계산 과정은 (498 + 501 + 503) / 3.0 이다.
 */
#include <stdio.h>

typedef struct {
    long sum;
    int min;
    int max;
} SensorStats;

static void add_sample(SensorStats *stats, int value) {
    stats->sum += value;
    if (value < stats->min) {
        stats->min = value;
    }
    if (value > stats->max) {
        stats->max = value;
    }
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n < 3 || n > 10000) {
        fprintf(stderr, "측정 횟수는 3~10000 사이여야 합니다.\n");
        return 1;
    }

    // 가능한 양 끝값으로 초기화하면 첫 측정부터 최솟값과 최댓값이 잡힌다.
    SensorStats stats = {.sum = 0, .min = 1023, .max = 0};
    for (int i = 0; i < n; ++i) {
        int value;
        if (scanf("%d", &value) != 1 || value < 0 || value > 1023) {
            fprintf(stderr, "%d번째 센서값을 확인하세요.\n", i + 1);
            return 1;
        }
        add_sample(&stats, value);
    }

    long middle_sum = stats.sum - stats.min - stats.max;
    // 나누기 전에 실수로 바꿔야 소수 부분이 남는다.
    printf("%.2f\n", (double)middle_sum / (n - 2));
    return 0;
}
